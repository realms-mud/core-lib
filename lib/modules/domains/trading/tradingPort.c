//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

private string portName = "Unknown Port";
private string portType = "coastal";
private string portAnchor = "";
private mapping specialties = ([]);
private mapping imports = ([]);
private mapping currentPrices = ([]);
private mapping marketModifiers = ([]);
private int lastPriceUpdate = 0;
private int SetupCompleted = 0;

// Available trade routes
private mapping tradeRoutes = ([]);
private mapping contracts = ([]);
private int contractGeneration = 0;
private string *availableGoods = ({});
private mapping acceptedContracts = ([]);
private mapping declinedContracts = ([]);
private mapping localMarketItems = ([]);
private mapping localMarketQuotes = ([]);
private int localMarketQuoteSequence = 0;

/////////////////////////////////////////////////////////////////////////////
private mixed copyContractValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyContractValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyContractValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected object localMarketPersistenceService()
{
    return getService("tradingMarketData");
}

/////////////////////////////////////////////////////////////////////////////
private string canonicalLocalMarketItem(string itemBlueprint)
{
    string ret = "";
    if (stringp(itemBlueprint))
    {
        ret = lower_case(itemBlueprint);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int calculateRouteDanger(string routeType, int days)
{
    int baseDanger = 5;
    
    switch(routeType)
    {
        case "maritime": 
        {
            baseDanger = 15; 
            break;
        }
        case "overland": 
        {
            baseDanger = 25; 
            break;
        }
        case "river": 
        {
            baseDanger = 10; 
            break;
        }
    }
    
    return baseDanger + (days * 2);
}

/////////////////////////////////////////////////////////////////////////////
private mapping registeredTradeRoutes()
{
    mapping ret = ([]);
    object tradingService = getService("trading");

    if (sizeof(portAnchor) && objectp(tradingService) &&
        function_exists("getAvailablePorts", tradingService))
    {
        object *availablePorts = tradingService->getAvailablePorts();
        foreach (string destination in m_indices(tradeRoutes))
        {
            foreach (object port in availablePorts)
            {
                if (objectp(port) &&
                    function_exists("getPortAnchor", port) &&
                    sizeof(port->getPortAnchor()) &&
                    lower_case(port->getPortName()) ==
                        lower_case(destination))
                {
                    mapping route = tradeRoutes[destination] + ([]);
                    route["destination anchor"] = port->getPortAnchor();
                    ret[port->getPortName()] = route;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int hasItemCategoryPriceRule(string category)
{
    return member(specialties, category) ||
        member(imports, category) || member(marketModifiers, category);
}

/////////////////////////////////////////////////////////////////////////////
private string getItemCategory(object item)
{
    string ret = "general";
    if (objectp(item))
    {
        string *categoryPriority = ({
            "spices", "grain", "wood", "metal", "clay", "stone",
            "leather", "textile", "trophy materials", "crystals",
            "jewelry", "potions", "musical instruments", "beer", "books",
            "weapons", "clothing", "armor", "food"
        });
        object tradingService = getService("trading");
        if (objectp(tradingService) &&
            function_exists("getTradingCategoriesForItem", tradingService))
        {
            string *categories = tradingService->
                getTradingCategoriesForItem(program_name(item));
            foreach (string category in categoryPriority)
            {
                if (member(categories, category) > -1 &&
                    hasItemCategoryPriceRule(category))
                {
                    ret = category;
                    break;
                }
            }
        }

        if (ret == "general")
        {
            string type = item->query("type");
            switch (type)
            {
                case "weapon":
                {
                    ret = "weapons";
                    break;
                }
                case "armor":
                {
                    ret = "armor";
                    break;
                }
                case "clothing":
                {
                    ret = "textiles";
                    break;
                }
                case "food":
                {
                    ret = "food";
                    break;
                }
                case "material":
                {
                    ret = "materials";
                    break;
                }
                case "tool":
                {
                    ret = "tools";
                    break;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private float calculatePriceModifier(object item)
{
    float modifier = 1.0;
    string itemType = getItemCategory(item);
    
    // Port specialization
    if (member(specialties, itemType))
    {
        modifier *= specialties[itemType];
    }
    
    // Import needs
    if (member(imports, itemType))
    {
        modifier *= imports[itemType];
    }
    
    // Market fluctuations
    if (member(marketModifiers, itemType))
    {
        modifier *= marketModifiers[itemType];
    }
    else
    {
        // Random daily fluctuation
        marketModifiers[itemType] = 0.85 + (random(30) / 100.0);
        modifier *= marketModifiers[itemType];
    }
    
    return modifier;
}

/////////////////////////////////////////////////////////////////////////////
private void invalidateCurrentPrices()
{
    currentPrices = ([]);
}

/////////////////////////////////////////////////////////////////////////////
private void generateMarketEvent()
{
    string *categories = ({ "weapons", "armor", "materials", "food", "textiles", "tools" });
    string affectedCategory = categories[random(sizeof(categories))];
    
    float modifier;
    string eventDesc;
    
    if (random(2))
    {
        // Price increase
        modifier = 1.5 + (random(50) / 100.0); // 150-200% of normal
        eventDesc = sprintf("High demand for %s drives prices up!", affectedCategory);
    }
    else
    {
        // Price decrease  
        modifier = 0.4 + (random(30) / 100.0); // 40-70% of normal
        eventDesc = sprintf("Market surplus of %s causes prices to drop!", affectedCategory);
    }
    
    marketModifiers[affectedCategory] = modifier;
    
    // Notify players in the area using configuration service
    object configDict = getService("configuration");
    string marketNews = configDict->decorate("Market News: ", "success", "quests", "3-bit") +
                       configDict->decorate(eventDesc, "description", "selector", "3-bit");
    
    tell_room(this_object(), sprintf("\n%s\n", marketNews));
}

/////////////////////////////////////////////////////////////////////////////
private void generatePrices()
{
    invalidateCurrentPrices();
    lastPriceUpdate = time();
    
    // Clear old modifiers
    marketModifiers = ([]);
    
    // Generate random market events
    if (random(20) == 0)
    {
        generateMarketEvent();
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping generateRandomContract()
{
    object tradingService = getService("trading");
    string *validItemTypes = ({});
    if (objectp(tradingService))
    {
        string *itemTypes = tradingService->getTradingTypes();
        foreach (string itemType in itemTypes)
        {
            if (stringp(itemType) &&
                sizeof(tradingService->getItemListForType(itemType)))
            {
                validItemTypes += ({ itemType });
            }
        }
    }

    string *destinations = m_indices(registeredTradeRoutes());
    if (!sizeof(validItemTypes) || !sizeof(destinations))
    {
        return ([]);
    }

    string itemType = validItemTypes[random(sizeof(validItemTypes))];
    
    int quantity = 10 + random(50);
    int baseReward = quantity * 100;
    
    string destination = destinations[random(sizeof(destinations))];
    
    return ([
        "item type": itemType,
        "quantity": quantity,
        "destination": destination,
        "reward": baseReward,
        "deadline": getService("trading")->generateDeadline(
            (7 + random(14)) * 1440),
        "description": sprintf("Deliver %d units of %s to %s", 
                              quantity, itemType, capitalize(destination))
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private void generateContracts()
{
    contracts = ([]);
    declinedContracts = ([]);
    contractGeneration++;
    
    // Generate random trading contracts
    for (int i = 0; i < 3; i++)
    {
        string contractId = sprintf("%s:%s:%d:contract_%d",
            lower_case(portName), lower_case(object_name(this_object())),
            contractGeneration, i);
        mapping contract = generateRandomContract();
        if (mappingp(contract) && sizeof(contract))
        {
            contracts[contractId] = contract;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public void addContract(string id, mapping contract)
{
    if (stringp(id) && mappingp(contract))
    {
        contracts[id] = copyContractValue(contract);
    }
}

/////////////////////////////////////////////////////////////////////////////
public void clearContracts()
{
    contracts = ([]);
    declinedContracts = ([]);
}

/////////////////////////////////////////////////////////////////////////////
public int acceptContract(string userId, string contractId)
{
    int ret = 0;
    if (!member(acceptedContracts, userId))
    {
        acceptedContracts[userId] = ({});
    }

    if (member(contracts, contractId) && 
        (member(acceptedContracts[userId], contractId) == -1))
    {
        acceptedContracts[userId] += ({ contractId });
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int revokeContract(string userId, string contractId)
{
    int ret = 0;
    if (member(acceptedContracts, userId))
    {
        if (member(acceptedContracts[userId], contractId) > -1)
        {
            acceptedContracts[userId] -= ({ contractId });
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int declineContract(string userId, string contractId)
{
    int ret = 0;
    if (stringp(userId) && sizeof(userId) &&
        stringp(contractId) && member(contracts, contractId) &&
        (!member(acceptedContracts, userId) ||
            member(acceptedContracts[userId], contractId) < 0))
    {
        if (!member(declinedContracts, userId))
        {
            declinedContracts[userId] = ({});
        }
        if (member(declinedContracts[userId], contractId) < 0)
        {
            declinedContracts[userId] += ({ contractId });
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int hasAcceptedContract(string userId, string contractId)
{
    return member(acceptedContracts, userId) && (member(acceptedContracts[userId], contractId) > -1);
}

/////////////////////////////////////////////////////////////////////////////
public mapping queryAvailableContracts(object user)
{
    string userId = user ? user->RealName() : 0;
    mapping result = ([]);
    foreach (string id in m_indices(contracts))
    {
        int declined = userId && member(declinedContracts, userId) &&
            member(declinedContracts[userId], id) > -1;
        if ((!userId || !hasAcceptedContract(userId, id)) && !declined)
        {
            result[id] = copyContractValue(contracts[id]);
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private int canDeliverContract(object user, string contractId)
{
    int ret = 0;
    if (objectp(user) && stringp(contractId) &&
        function_exists("getActiveContracts", user) &&
        user->has("trader"))
    {
        mapping activeContracts = user->getActiveContracts();
        if (mappingp(activeContracts) &&
            member(activeContracts, contractId) &&
            mappingp(activeContracts[contractId]))
        {
            mapping contract = activeContracts[contractId];
            int sourceMatches = 0;
            if (stringp(contract["source port"]))
            {
                sourceMatches = lower_case(contract["source port"]) ==
                    lower_case(portName);
            }
            else
            {
                sourceMatches = hasAcceptedContract(user->RealName(),
                    contractId) && member(contracts, contractId);
            }

            ret = sourceMatches && stringp(contract["destination"]) &&
                stringp(contract["item type"]) &&
                (to_int(contract["quantity"]) > 0);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int deliverContract(object user, string contractId)
{
    int delivered = 0;
    if (canDeliverContract(user, contractId) &&
        function_exists("getVehicleForTradeRun", user) &&
        function_exists("getCurrentLocation", user))
    {
        object vehicle = user->getVehicleForTradeRun(contractId);
        mapping userContracts = user->getActiveContracts();
        if (objectp(vehicle) && mappingp(userContracts) &&
            member(userContracts, contractId) &&
            mappingp(userContracts[contractId]) &&
            function_exists("getLocation", vehicle) &&
            stringp(userContracts[contractId]["destination"]) &&
            stringp(user->getCurrentLocation()) &&
            stringp(vehicle->getLocation()) &&
            lower_case(user->getCurrentLocation()) ==
                lower_case(userContracts[contractId]["destination"]) &&
            lower_case(vehicle->getLocation()) ==
                lower_case(userContracts[contractId]["destination"]))
        {
            mapping activeContract = userContracts[contractId] + ([]);
            mapping contract = activeContract;
            int requiredAmount = to_int(contract["quantity"]);
            int alreadyDelivered = to_int(activeContract["delivered"]);
            int remaining = requiredAmount - alreadyDelivered;
            mapping blueprintQuantities = ([]);
            mapping removals = ([]);
            int available = 0;

            if (remaining > 0)
            {
                object tradingDict = getService("trading");
                string itemType = contract["item type"];
                string *validBlueprints =
                    tradingDict->getItemListForType(itemType);

                foreach (string blueprint in validBlueprints)
                {
                    int qty = vehicle->getCargoQuantity(blueprint);
                    if (qty > 0)
                    {
                        blueprintQuantities[blueprint] = qty;
                        available += qty;
                    }
                }

                if (available > 0)
                {
                    int toDeliver = (available < remaining) ?
                        available : remaining;
                    int leftToRemove = toDeliver;

                    foreach (string blueprint in
                        m_indices(blueprintQuantities))
                    {
                        int qty = blueprintQuantities[blueprint];
                        int removeQty = (qty < leftToRemove) ?
                            qty : leftToRemove;
                        if (removeQty > 0)
                        {
                            removals[blueprint] = removeQty;
                            leftToRemove -= removeQty;
                        }
                    }

                    int removed = 1;
                    string *removedBlueprints = ({});
                    foreach (string blueprint in m_indices(removals))
                    {
                        if (removed)
                        {
                            if (vehicle->removeCargo(blueprint,
                                removals[blueprint]))
                            {
                                removedBlueprints += ({ blueprint });
                            }
                            else
                            {
                                removed = 0;
                            }
                        }
                    }

                    if (removed)
                    {
                        activeContract["delivered"] =
                            alreadyDelivered + toDeliver;
                        if (user->setActiveContract(contractId,
                            activeContract))
                        {
                            delivered = toDeliver;
                        }
                        else
                        {
                            removed = 0;
                        }
                    }

                    if (!removed)
                    {
                        foreach (string blueprint in removedBlueprints)
                        {
                            vehicle->addCargo(blueprint,
                                removals[blueprint]);
                        }
                    }
                }
            }
        }
    }
    return delivered;
}

/////////////////////////////////////////////////////////////////////////////
private void clearMarketModifier(string category)
{
    if (member(marketModifiers, category))
    {
        m_delete(marketModifiers, category);
        invalidateCurrentPrices();
    }
}

/////////////////////////////////////////////////////////////////////////////
public void setPortName(string name)
{
    if (name && stringp(name))
    {
        portName = name;
    }
}

/////////////////////////////////////////////////////////////////////////////
public string getPortName()
{
    return portName;
}

/////////////////////////////////////////////////////////////////////////////
public void setPortType(string type)
{
    if (member(({ "coastal", "river", "inland", "capital" }), type) > -1)
    {
        portType = type;
    }
}

/////////////////////////////////////////////////////////////////////////////
public string getPortType()
{
    return portType;
}

/////////////////////////////////////////////////////////////////////////////
public void addSpecialty(string itemType, float priceModifier)
{
    specialties[itemType] = priceModifier;
    invalidateCurrentPrices();
}

/////////////////////////////////////////////////////////////////////////////
public string *getSpecialties()
{
    return m_indices(specialties) + ({});
}

/////////////////////////////////////////////////////////////////////////////
public void addImportNeed(string itemType, float priceModifier)
{
    imports[itemType] = priceModifier;
    invalidateCurrentPrices();
}

/////////////////////////////////////////////////////////////////////////////
public string *getImportNeeds()
{
    return m_indices(imports) + ({});
}

/////////////////////////////////////////////////////////////////////////////
public void setAvailableGoods(string *goods)
{
    if (pointerp(goods)) {
        availableGoods = goods;
    }
}

/////////////////////////////////////////////////////////////////////////////
public string *getAvailableGoods()
{
    return availableGoods + ({});
}

/////////////////////////////////////////////////////////////////////////////
public varargs void addTradeRoute(string routeType, string destination,
    int days, string *combatEvents, string factionPatrol)
{
    mapping route = ([
        "type": routeType,
        "days": days,
        "danger": calculateRouteDanger(routeType, days),
        "combat events configured": 1,
        "pirates present": pointerp(combatEvents) &&
            member(combatEvents, "pirates") >= 0,
        "bandits present": pointerp(combatEvents) &&
            member(combatEvents, "bandits") >= 0
    ]);
    object factionService = getService("factions");
    if (stringp(factionPatrol) && sizeof(factionPatrol) &&
        objectp(factionService) &&
        factionService->isValidFaction(factionPatrol))
    {
        route["faction patrol"] = factionPatrol;
    }
    tradeRoutes[destination] = route;
}

/////////////////////////////////////////////////////////////////////////////
public void setPortAnchor(string anchor)
{
    portAnchor = stringp(anchor) ? anchor : "";
}

/////////////////////////////////////////////////////////////////////////////
public string getPortAnchor()
{
    return portAnchor;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getTradeRoutes()
{
    return registeredTradeRoutes();
}

/////////////////////////////////////////////////////////////////////////////
public int getItemPrice(string itemBlueprint)
{
    int ret = 0;

    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (member(localMarketItems, itemKey))
    {
        mapping market = localMarketItems[itemKey];
        object item = load_object(itemBlueprint);
        if (objectp(item) && item->query("value") > 0)
        {
            ret = to_int(item->query("value") * 100 *
                market["local factor"]);
        }
    }
    else if (!sizeof(localMarketItems) &&
        (!sizeof(availableGoods) ||
        member(availableGoods, itemBlueprint) > -1))
    {
        // Check if we need to update prices
        if ((time() - lastPriceUpdate) > 3600)
        {
            generatePrices();
        }
    
        if (member(currentPrices, itemBlueprint))
        {
            ret = currentPrices[itemBlueprint];
        }
        else
        {
            // Calculate price for new item
            object item = load_object(itemBlueprint);
            if (item)
            {
                int basePrice = item->query("value") * 100;
                float modifier = calculatePriceModifier(item);
            
                currentPrices[itemBlueprint] = to_int(basePrice * modifier);
                ret = currentPrices[itemBlueprint];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void configureLocalMarketEntry(string itemBlueprint, float localFactor,
    int stock, int target, int seed, int merchantBudget,
    int spreadBasisPoints)
{
    if (spreadBasisPoints < 0 || spreadBasisPoints > 5000)
    {
        raise_error(sprintf("The local market spread for %s at %s must be "
            "between 0 and 5000 basis points.\n", itemBlueprint, portName));
    }
    else if (stringp(itemBlueprint) && localFactor > 0.0 && stock >= 0 &&
        target > 0 && stock <= target && merchantBudget >= 0)
    {
        object item = load_object(itemBlueprint);
        if (objectp(item))
        {
            int seedOffset = seed % 3;
            if (seedOffset < 0)
            {
                seedOffset += 3;
            }
            stock += seedOffset;
            target += seedOffset;
            mapping persisted = localMarketPersistenceService()->
                initializeLocalMarketStock(portName, itemBlueprint, stock,
                    target, merchantBudget);
            if (mappingp(persisted) && intp(persisted["stock"]) &&
                persisted["stock"] >= 0 && intp(persisted["target"]) &&
                persisted["target"] > 0 &&
                persisted["stock"] <= persisted["target"] &&
                intp(persisted["budget"]) && persisted["budget"] >= 0 &&
                intp(persisted["revision"]) && persisted["revision"] >= 0)
            {
                string itemKey = canonicalLocalMarketItem(itemBlueprint);
                localMarketItems[itemKey] = ([
                    "blueprint": itemBlueprint,
                    "local factor": localFactor,
                    "stock": persisted["stock"],
                    "target": persisted["target"],
                    "budget": persisted["budget"],
                    "budget limit": merchantBudget,
                    "spread basis points": spreadBasisPoints,
                    "seed": seed,
                    "revision": persisted["revision"]
                ]);
                localMarketQuotes = ([]);
                localMarketQuoteSequence = 0;
                invalidateCurrentPrices();
            }
            else
            {
                raise_error(sprintf("Local market stock for %s at %s could "
                    "not be initialized.\n", itemBlueprint, portName));
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public void configureLocalMarketItemWithBudget(string itemBlueprint,
    float localFactor, int stock, int target, int seed, int merchantBudget)
{
    configureLocalMarketEntry(itemBlueprint, localFactor, stock, target, seed,
        merchantBudget, 0);
}

/////////////////////////////////////////////////////////////////////////////
public void configureLocalMarketItemWithSpreadAndBudget(string itemBlueprint,
    float localFactor, int stock, int target, int seed, int merchantBudget,
    int spreadBasisPoints)
{
    configureLocalMarketEntry(itemBlueprint, localFactor, stock, target, seed,
        merchantBudget, spreadBasisPoints);
}

/////////////////////////////////////////////////////////////////////////////
public void configureLocalMarketItem(string itemBlueprint,
    float localFactor, int stock, int target, int seed)
{
    object item = stringp(itemBlueprint) ? load_object(itemBlueprint) : 0;
    int merchantBudget = 0;

    if (objectp(item) && target > 0 && item->query("value") > 0)
    {
        merchantBudget = to_int(item->query("value") * 100 *
            localFactor * target);
    }

    configureLocalMarketItemWithBudget(itemBlueprint, localFactor, stock,
        target, seed, merchantBudget);
}

/////////////////////////////////////////////////////////////////////////////
public void configureLocalMarketSchedule(string itemBlueprint,
    int restockRate, int consumeRate, int intervalSeconds)
{
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (!member(localMarketItems, itemKey) ||
        restockRate < 0 || restockRate > 10000 ||
        consumeRate < 0 || consumeRate > 10000 ||
        (restockRate == 0 && consumeRate == 0) ||
        intervalSeconds <= 0 || intervalSeconds > 604800)
    {
        raise_error(sprintf("Invalid local market schedule for %s at %s.\n",
            itemBlueprint, portName));
    }
    else
    {
        mapping market = localMarketItems[itemKey];
        object item = load_object(itemBlueprint);
        int creditPerUnit = objectp(item) ?
            to_int(item->query("value") * 100 * market["local factor"]) : 0;
        mapping persisted = localMarketPersistenceService()->
            configureLocalMarketSchedule(portName, itemBlueprint,
                restockRate, consumeRate, intervalSeconds,
                market["budget limit"], creditPerUnit, time());

        if (mappingp(persisted) && persisted["configured"] &&
            intp(persisted["restock rate"]) &&
            intp(persisted["consume rate"]) &&
            intp(persisted["interval"]) &&
            intp(persisted["last schedule time"]))
        {
            market["schedule"] = persisted + ([]);
            localMarketItems[itemKey] = market;
        }
        else
        {
            raise_error(sprintf("Local market schedule for %s at %s could "
                "not be configured.\n", itemBlueprint, portName));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public string *getScheduledLocalMarketItems()
{
    string *ret = ({});
    foreach (string itemKey in m_indices(localMarketItems))
    {
        if (mappingp(localMarketItems[itemKey]["schedule"]))
        {
            ret += ({ localMarketItems[itemKey]["blueprint"] });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping advanceLocalMarketSchedule(string itemBlueprint, int now,
    int maxPeriods)
{
    mapping ret = ([]);
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (!member(localMarketItems, itemKey) ||
        !mappingp(localMarketItems[itemKey]["schedule"]) ||
        now <= 0 || maxPeriods <= 0 || maxPeriods > 8)
    {
        raise_error(sprintf("Invalid local market schedule advance for %s "
            "at %s.\n", itemBlueprint, portName));
    }
    else
    {
        ret = localMarketPersistenceService()->advanceLocalMarketSchedule(
            portName, itemBlueprint, now, maxPeriods);
        if (mappingp(ret) && intp(ret["stock"]) &&
            intp(ret["target"]) && intp(ret["budget"]) &&
            intp(ret["revision"]))
        {
            mapping market = localMarketItems[itemKey];
            market["stock"] = ret["stock"];
            market["target"] = ret["target"];
            market["budget"] = ret["budget"];
            market["revision"] = ret["revision"];
            market["schedule"] = ret + ([]);
            localMarketItems[itemKey] = market;
            localMarketQuotes = ([]);
            invalidateCurrentPrices();
        }
        else
        {
            raise_error(sprintf("Local market schedule for %s at %s "
                "returned invalid state.\n", itemBlueprint, portName));
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int hasLocalMarket()
{
    return sizeof(localMarketItems) > 0;
}

/////////////////////////////////////////////////////////////////////////////
public int supportsLocalMarketItem(string itemBlueprint)
{
    return member(localMarketItems,
        canonicalLocalMarketItem(itemBlueprint)) != 0;
}

/////////////////////////////////////////////////////////////////////////////
public string *getLocalMarketItems()
{
    string *ret = ({});
    foreach(string itemKey in m_indices(localMarketItems))
    {
        ret += ({ localMarketItems[itemKey]["blueprint"] });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getLocalMarketConfiguration(string itemBlueprint)
{
    mapping ret = ([]);
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (member(localMarketItems, itemKey))
    {
        mapping market = localMarketItems[itemKey];
        ret = ([
            "blueprint": market["blueprint"],
            "local factor": market["local factor"],
            "stock": market["stock"],
            "target": market["target"],
            "budget": market["budget"],
            "budget limit": market["budget limit"],
            "spread basis points": market["spread basis points"]
        ]);
        if (mappingp(market["schedule"]))
        {
            ret["schedule"] = market["schedule"] + ([]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int getLocalMarketStock(string itemBlueprint)
{
    int ret = 0;
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (member(localMarketItems, itemKey))
    {
        ret = localMarketItems[itemKey]["stock"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int getLocalMarketCapacity(string itemBlueprint)
{
    int ret = 0;
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (member(localMarketItems, itemKey))
    {
        mapping market = localMarketItems[itemKey];
        ret = market["target"] - market["stock"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int getLocalMarketBudget(string itemBlueprint)
{
    int ret = 0;
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (member(localMarketItems, itemKey))
    {
        ret = localMarketItems[itemKey]["budget"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping calculateMarginalLocalMarketPrices(int basePrice,
    int stock, int target, int quantity, string action,
    int spreadBasisPoints)
{
    mapping ret = ([
        "total": 0,
        "first unit price": 0,
        "last unit price": 0,
        "average unit price": 0,
        "executable quantity": quantity
    ]);

    for (int i = 0; i < quantity; i++)
    {
        int lowerStock = (action == "buy") ?
            stock - i - 1 : stock + i;
        int factorNumerator = 5 * (6 * target - 2 * lowerStock - 1);
        int priceDenominator = 20 * target;
        int unitPrice = 0;

        if (factorNumerator < 12 * target)
        {
            factorNumerator = 12 * target;
        }
        else if (factorNumerator > 32 * target)
        {
            factorNumerator = 32 * target;
        }

        int spreadFactor = (action == "buy") ?
            10000 + spreadBasisPoints : 10000 - spreadBasisPoints;
        int priceNumerator = basePrice * factorNumerator * spreadFactor;
        int adjustedDenominator = priceDenominator * 10000;
        if (action == "buy")
        {
            unitPrice = (priceNumerator + adjustedDenominator - 1) /
                adjustedDenominator;
        }
        else
        {
            unitPrice = priceNumerator / adjustedDenominator;
        }
        if (unitPrice < 1)
        {
            unitPrice = 1;
        }
        if (i == 0)
        {
            ret["first unit price"] = unitPrice;
        }
        ret["last unit price"] = unitPrice;
        ret["total"] += unitPrice;
    }

    ret["average unit price"] = to_float(ret["total"]) / quantity;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping calculateLocalMarketQuote(string itemBlueprint,
    int quantity, string action)
{
    mapping ret = ([]);
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (member(localMarketItems, itemKey) && quantity > 0 &&
        stringp(action) &&
        member(({ "buy", "sell" }), action) >= 0)
    {
        mapping market = localMarketItems[itemKey];
        int stock = market["stock"];
        int target = market["target"];
        int budget = market["budget"];
        int available = (action == "buy") ? stock : target - stock;
        object item = load_object(itemBlueprint);

        if (objectp(item) && item->query("value") > 0 &&
            quantity <= available && budget >= 0)
        {
            int basePrice = to_int(item->query("value") * 100 *
                market["local factor"]);

            if (basePrice > 0)
            {
                mapping prices = calculateMarginalLocalMarketPrices(
                    basePrice, stock, target, quantity, action,
                    market["spread basis points"]);
                int total = prices["total"];

                if (total > 0 && (action == "buy" || total <= budget))
                {
                    ret = prices + ([
                        "item": itemBlueprint,
                        "action": action,
                        "quantity": quantity,
                        "unit price": total / quantity,
                        "revision": market["revision"],
                        "stock": stock,
                        "target": target,
                        "budget": budget,
                        "spread basis points":
                            market["spread basis points"],
                        "valid": 1
                    ]);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string localMarketQuoteFailureReason(string itemBlueprint,
    int quantity, string action)
{
    string ret = "The market cannot quote this order.";
    string itemKey = canonicalLocalMarketItem(itemBlueprint);
    if (!member(localMarketItems, itemKey))
    {
        ret = "This market does not trade that item.";
    }
    else if (quantity <= 0 ||
        member(({ "buy", "sell" }), action) < 0)
    {
        ret = "The requested market order is invalid.";
    }
    else
    {
        mapping market = localMarketItems[itemKey];
        int available = action == "buy" ? market["stock"] :
            market["target"] - market["stock"];
        if (quantity > available && action == "buy")
        {
            ret = available > 0 ?
                sprintf("The market can sell only %d of %d units; reduce "
                    "the request. This order will not partially fill.",
                    available, quantity) :
                "The market is out of stock; this purchase cannot be filled.";
        }
        else if (quantity > available)
        {
            ret = available > 0 ?
                sprintf("The market can accept only %d of %d units; %d "
                    "unit%s will remain aboard your vehicles. Reduce the "
                    "request.",
                    available, quantity, quantity - available,
                    quantity - available == 1 ? "" : "s") :
                sprintf("The market has no room for more stock; all %d "
                    "units remain in your vehicle.", quantity);
        }
        else if (action == "sell" && market["budget"] >= 0)
        {
            object item = load_object(itemBlueprint);
            if (objectp(item) && item->query("value") > 0)
            {
                int basePrice = to_int(item->query("value") * 100 *
                    market["local factor"]);
                mapping prices = calculateMarginalLocalMarketPrices(
                    basePrice, market["stock"], market["target"], quantity,
                    action, market["spread basis points"]);
                if (prices["total"] > market["budget"])
                {
                    ret = sprintf("The merchant has %d gold but this order "
                        "costs %d; no cargo moved.",
                        market["budget"], prices["total"]);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping previewLocalMarketOrder(string itemBlueprint, int quantity,
    string action)
{
    mapping ret = calculateLocalMarketQuote(itemBlueprint, quantity, action);
    if (!sizeof(ret))
    {
        ret = ([
            "valid": 0,
            "failure": localMarketQuoteFailureReason(itemBlueprint,
                quantity, action)
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping quoteLocalMarketOrder(string itemBlueprint, int quantity,
    string action)
{
    mapping quote = calculateLocalMarketQuote(itemBlueprint, quantity,
        action);
    if (mappingp(quote) && sizeof(quote))
    {
        if (sizeof(localMarketQuotes) >= 256)
        {
            localMarketQuotes = ([]);
        }
        localMarketQuoteSequence++;
        string itemKey = canonicalLocalMarketItem(itemBlueprint);
        string id = sprintf("%s:%s:%d:%d", lower_case(portName), itemKey,
            localMarketItems[itemKey]["revision"],
            localMarketQuoteSequence);
        quote["id"] = id;
        localMarketQuotes[id] = quote + ([]);
    }
    return quote;
}

/////////////////////////////////////////////////////////////////////////////
public mapping queryLocalMarketQuote(string quoteId)
{
    mapping ret = ([]);
    if (member(localMarketQuotes, quoteId))
    {
        ret = localMarketQuotes[quoteId] + ([]);
        string itemKey = canonicalLocalMarketItem(ret["item"]);
        ret["current"] = member(localMarketItems, itemKey) &&
            (ret["revision"] == localMarketItems[itemKey]["revision"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int applyLocalMarketSettlement(mapping settlement)
{
    int ret = 0;

    if (mappingp(settlement) && member(settlement, "settled") &&
        settlement["settled"] && stringp(settlement["item"]) &&
        stringp(settlement["port"]) &&
        lower_case(settlement["port"]) == lower_case(portName) &&
        intp(settlement["stock"]) && intp(settlement["target"]) &&
        intp(settlement["revision"]) && settlement["stock"] >= 0 &&
        settlement["target"] > 0 &&
        settlement["stock"] <= settlement["target"] &&
        member(settlement, "budget") &&
        intp(settlement["budget"]) && settlement["budget"] >= 0 &&
        settlement["revision"] > 0)
    {
        string itemKey = canonicalLocalMarketItem(settlement["item"]);
        if (member(localMarketItems, itemKey))
        {
            mapping market = localMarketItems[itemKey];
            if (settlement["revision"] >= market["revision"])
            {
                market["stock"] = settlement["stock"];
                market["target"] = settlement["target"];
                market["budget"] = settlement["budget"];
                market["revision"] = settlement["revision"];
                localMarketItems[itemKey] = market;
                localMarketQuotes = ([]);
                invalidateCurrentPrices();
            }
            ret = 1;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected int settleLocalMarketQuote(string quoteId)
{
    int ret = 0;
    mapping quote = queryLocalMarketQuote(quoteId);
    if (mappingp(quote) && sizeof(quote) && quote["current"])
    {
        string itemKey = canonicalLocalMarketItem(quote["item"]);
        mapping market = localMarketItems[itemKey];
        int stockChange = (quote["action"] == "buy") ?
            -quote["quantity"] : quote["quantity"];
        int newStock = market["stock"] + stockChange;
        int budgetChange = (quote["action"] == "buy") ?
            quote["total"] : -quote["total"];
        int newBudget = market["budget"] + budgetChange;
        if (newStock >= 0 && newStock <= market["target"] &&
            newBudget >= 0)
        {
            mapping persisted = ([]);
            mixed failure = catch(
                persisted = localMarketPersistenceService()->
                settleLocalMarketStock(portName, quote["item"],
                    quoteId, quote["action"], quote["quantity"],
                    quote["total"],
                    market["revision"], market["stock"],
                    market["budget"], market["target"], newStock,
                    newBudget); nolog);
            if (failure)
            {
                catch(
                    getService("log")->log("DBERROR", sprintf(
                        "Local market stock settlement failed for %s/%s: %O",
                        portName, quote["item"], failure));
                    nolog);
            }
            else if (mappingp(persisted) &&
                member(persisted, "settled") &&
                member(persisted, "stock") &&
                member(persisted, "target") &&
                member(persisted, "budget") &&
                member(persisted, "revision"))
            {
                persisted["item"] = quote["item"];
                persisted["port"] = portName;
                ret = applyLocalMarketSettlement(persisted);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getContracts()
{
    mapping ret = ([]);
    foreach (string id in m_indices(contracts))
    {
        ret[id] = copyContractValue(contracts[id]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int isPort()
{
    return 1;
}

/////////////////////////////////////////////////////////////////////////////
public void adjustMarketPrices(string category, float modifier, int duration)
{
    marketModifiers[category] = modifier;
    invalidateCurrentPrices();
    call_out("clearMarketModifier", duration, category);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void reset()
{
    ::reset();
    generatePrices();
    generateContracts();
}

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    object TradingService = getService("trading");
    if (TradingService && (portName != "Unknown Port"))
    {
        TradingService->registerPort(this_object());
    }
}
