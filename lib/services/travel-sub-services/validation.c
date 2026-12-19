//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
protected nomask mixed copyTravelValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyTravelValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyTravelValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int validTravelEventData(mapping eventData)
{
    int ret = mappingp(eventData) &&
        member(({ "pirates", "bandits", "storm", "merchant", "flotsam",
            "none" }),
            eventData["type"]) >= 0 &&
        intp(eventData["damage"]) && eventData["damage"] >= 0 &&
        intp(eventData["loot"]) && eventData["loot"] >= 0 &&
        intp(eventData["bribe cost"]) && eventData["bribe cost"] >= 0;

    if (ret && member(eventData, "provider"))
    {
        ret = stringp(eventData["provider"]) &&
            sizeof(eventData["provider"]) > 0 &&
            sizeof(eventData["provider"]) <= 128;
        if (ret)
        {
            if (eventData["provider"] == "pirate crew")
            {
                ret = eventData["type"] == "pirates";
            }
            else if (eventData["provider"] == "outlaw band")
            {
                ret = eventData["type"] == "bandits";
            }
            else if (eventData["provider"] == "faction patrol")
            {
                ret = member(({ "pirates", "bandits" }),
                    eventData["type"]) >= 0;
            }
            else if (eventData["provider"] == "weather")
            {
                ret = eventData["type"] == "storm";
            }
            else if (eventData["provider"] == "passing merchant")
            {
                ret = eventData["type"] == "merchant";
            }
            else if (eventData["provider"] == "abandoned goods")
            {
                ret = eventData["type"] == "flotsam";
            }
            else if (eventData["provider"] == "quiet route")
            {
                ret = eventData["type"] == "none";
            }
            else
            {
                ret = 0;
            }
        }
    }
    if (ret && member(eventData, "objective"))
    {
        ret = stringp(eventData["objective"]) &&
            sizeof(eventData["objective"]) > 0 &&
            sizeof(eventData["objective"]) <= 256;
    }
    if (ret && member(eventData, "outcome policy"))
    {
        ret = member(({ "vehicle combat", "vehicle damage",
            "no settlement", "cash salvage", "no effect" }),
            eventData["outcome policy"]) >= 0;
    }
    if (ret && member(eventData, "peaceful options"))
    {
        ret = pointerp(eventData["peaceful options"]) &&
            sizeof(eventData["peaceful options"]) <= 8;
        if (ret)
        {
            foreach (mixed option in eventData["peaceful options"])
            {
                ret &&= member(({ "bribe", "retreat", "continue" }),
                    option) >= 0;
            }
        }
    }
    if (ret && member(eventData, "cooldown key"))
    {
        ret = stringp(eventData["cooldown key"]) &&
            sizeof(eventData["cooldown key"]) <= 192 &&
            intp(eventData["cooldown minutes"]) &&
            eventData["cooldown minutes"] >= 0 &&
            eventData["cooldown minutes"] <= 10080;
    }
    else if (ret && member(eventData, "cooldown minutes"))
    {
        ret = 0;
    }
    if (ret && member(eventData, "reputation outcomes"))
    {
        ret = eventData["provider"] == "faction patrol" &&
            mappingp(eventData["reputation outcomes"]) &&
            sizeof(eventData["reputation outcomes"]) <= 4;
        if (ret)
        {
            foreach (mixed outcome, mixed delta in
                eventData["reputation outcomes"])
            {
                ret &&= member(({ "victory", "defeat", "escape",
                    "retreat",
                    "surrender" }), outcome) >= 0 &&
                    intp(delta) && delta >= -100 && delta <= 100;
            }
        }
    }
    if (ret && member(eventData, "faction path"))
    {
        object factionService = getService("factions");
        ret = objectp(factionService) &&
            eventData["provider"] == "faction patrol" &&
            stringp(eventData["faction path"]) &&
            factionService->isValidFaction(eventData["faction path"]) &&
            stringp(eventData["faction disposition"]) &&
            member(({ "hostile", "enemy", "betrayed" }),
                eventData["faction disposition"]) >= 0;
    }
    else if (ret && eventData["provider"] == "faction patrol")
    {
        ret = 0;
    }
    if (ret && member(eventData, "opponent provider"))
    {
        object factionService = getService("factions");
        ret = objectp(factionService) &&
            stringp(eventData["opponent provider"]) &&
            factionService->isValidFaction(
                eventData["opponent provider"]) &&
            ((eventData["provider"] == "pirate crew" &&
                eventData["opponent provider"] ==
                    "/lib/modules/factions/pirates.c") ||
            (eventData["provider"] == "outlaw band" &&
                eventData["opponent provider"] ==
                    "/lib/modules/factions/brigands.c") ||
            (eventData["provider"] == "faction patrol" &&
                eventData["opponent provider"] ==
                    eventData["faction path"]));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validTravelEventForRoute(mapping routeInfo,
    mapping eventData)
{
    int ret = mappingp(routeInfo) && stringp(routeInfo["type"]) &&
        validTravelEventData(eventData);
    int hasCombatConfiguration = mappingp(routeInfo) &&
        member(m_indices(routeInfo), "combat events configured") >= 0;

    if (ret && eventData["type"] == "pirates")
    {
        ret = routeInfo["type"] == "maritime";
    }
    else if (ret && eventData["type"] == "bandits")
    {
        ret = member(({ "land", "overland", "river" }),
            routeInfo["type"]) >= 0;
    }
    if (ret && hasCombatConfiguration)
    {
        ret = routeInfo["combat events configured"] == 1 &&
            intp(routeInfo["pirates present"]) &&
            (routeInfo["pirates present"] == 0 ||
                routeInfo["pirates present"] == 1) &&
            intp(routeInfo["bandits present"]) &&
            (routeInfo["bandits present"] == 0 ||
                routeInfo["bandits present"] == 1);
        if (ret && eventData["type"] == "pirates")
        {
            ret = routeInfo["pirates present"];
        }
        else if (ret && eventData["type"] == "bandits")
        {
            ret = routeInfo["bandits present"];
        }
    }
    if (ret && eventData["provider"] == "faction patrol")
    {
        ret = stringp(routeInfo["faction patrol"]) &&
            routeInfo["faction patrol"] == eventData["faction path"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validTravelEventForUser(object user, mapping routeInfo,
    mapping eventData)
{
    int ret = validTravelEventForRoute(routeInfo, eventData);

    if (ret && eventData["provider"] == "faction patrol")
    {
        object factionModule = 0;
        if (objectp(user) &&
            function_exists("factionDispositionToward", user))
        {
            factionModule = user;
        }
        else if (objectp(user) && function_exists("getModule", user))
        {
            factionModule = user->getModule("factions");
        }
        string disposition = objectp(factionModule) &&
            function_exists("factionDispositionToward", factionModule) ?
            factionModule->factionDispositionToward(eventData["faction path"])
            : "";
        ret = member(({ "hostile", "enemy", "betrayed" }),
            disposition) >= 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int validTravelEncounterResult(mapping result)
{
    return mappingp(result) &&
        member(({ "engage", "guard", "retreat", "surrender" }),
            result["order"]) >= 0 &&
        mappingp(result["rolls"]) &&
        intp(result["damage"]) && result["damage"] >= 0 &&
        intp(result["structure after"]) &&
        result["structure after"] >= 0 &&
        stringp(result["cargo item"]) &&
        intp(result["cargo after"]) && result["cargo after"] >= 0 &&
        intp(result["continues"]) &&
        (result["continues"] == 0 || result["continues"] == 1) &&
        stringp(result["outcome"]) && sizeof(result["outcome"]) &&
        intp(result["loot"]) && result["loot"] == 0 &&
        (!member(result, "round") ||
            (intp(result["round"]) && result["round"] > 0)) &&
        (!member(result, "enemy strength before") &&
            !member(result, "enemy strength after") ||
            (intp(result["enemy strength before"]) &&
                result["enemy strength before"] > 0 &&
                intp(result["enemy strength after"]) &&
                result["enemy strength after"] >= 0 &&
                result["enemy strength after"] <=
                    result["enemy strength before"]));
}

/////////////////////////////////////////////////////////////////////////////
public nomask int activeJourney(mapping journey)
{
    return mappingp(journey) &&
        member(({ "departed", "encounter", "event resolved", "ready" }),
            journey["status"]) >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validJourneyFields(mapping journey)
{
    return stringp(journey["request id"]) &&
        sizeof(journey["request id"]) &&
        stringp(journey["origin"]) && sizeof(journey["origin"]) &&
        stringp(journey["destination"]) &&
        sizeof(journey["destination"]) &&
        stringp(journey["vehicle id"]) &&
        mappingp(journey["route info"]) &&
        stringp(journey["route info"]["type"]) &&
        intp(journey["route info"]["days"]) &&
        journey["route info"]["days"] >= 0 &&
        intp(journey["route info"]["danger"]) &&
        journey["route info"]["danger"] >= 0 &&
        journey["route info"]["danger"] <= 100 &&
        intp(journey["travel cost"]) && journey["travel cost"] >= 0 &&
        member(({ "departed", "encounter", "event resolved",
            "ready", "arrived", "failed" }), journey["status"]) >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validOptionalJourneyFields(mapping journey)
{
    int ret = 1;

    if (member(journey, "arrival minute"))
    {
        ret = intp(journey["arrival minute"]) &&
            journey["arrival minute"] >= 0;
    }
    if (ret && member(journey, "encounter round"))
    {
        ret = intp(journey["encounter round"]) &&
            journey["encounter round"] > 0;
    }
    if (ret && member(journey, "enemy strength"))
    {
        ret = intp(journey["enemy strength"]) &&
            journey["enemy strength"] >= 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validJourneyRounds(mapping journey)
{
    int ret = pointerp(journey["encounter rounds"]);

    if (ret)
    {
        foreach (mixed roundResult in journey["encounter rounds"])
        {
            ret &&= mappingp(roundResult) &&
                validTravelEncounterResult(roundResult);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validResolvedJourney(mapping journey)
{
    int ret = validTravelEventForRoute(journey["route info"],
        journey["event data"]) &&
        intp(journey["continues"]) &&
        (journey["continues"] == 0 || journey["continues"] == 1);

    if (ret && member(journey, "encounter result"))
    {
        ret = member(({ "pirates", "bandits" }),
            journey["event data"]["type"]) >= 0 &&
            validTravelEncounterResult(journey["encounter result"]) &&
            journey["encounter order"] ==
                journey["encounter result"]["order"] &&
            journey["continues"] ==
                journey["encounter result"]["continues"];
    }
    if (ret && member(journey, "encounter result"))
    {
        mapping result = journey["encounter result"];
        object travelService = getService("travel");
        string reputationOutcome = travelService->
            factionPatrolReputationOutcome(result);
        int expectedDelta = sizeof(reputationOutcome) ?
            travelService->factionPatrolReputationDelta(
                journey["event data"], reputationOutcome) : 0;
        int hasReputationDelta = member(m_indices(result),
            "faction reputation delta") >= 0;

        if (expectedDelta)
        {
            ret = hasReputationDelta &&
                intp(result["faction reputation delta"]) &&
                result["faction reputation delta"] == expectedDelta;
        }
        else
        {
            ret = !hasReputationDelta;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validJourneyEventData(mapping journey)
{
    int ret = !member(journey, "event data");

    if (!ret && mappingp(journey["event data"]))
    {
        ret = !sizeof(journey["event data"]) ||
            validTravelEventForRoute(journey["route info"],
                journey["event data"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validHaulingOrder(mapping order)
{
    int ret = mappingp(order) &&
        stringp(order["order id"]) && sizeof(order["order id"]) &&
        stringp(order["item"]) && sizeof(order["item"]) &&
        intp(order["quantity"]) && order["quantity"] > 0 &&
        intp(order["max batch"]) && order["max batch"] >=
            order["quantity"] &&
        intp(order["reserve floor"]) && order["reserve floor"] >= 0 &&
        intp(order["minimum sell price"]) &&
        order["minimum sell price"] >= 0 &&
        stringp(order["failure policy"]) &&
        order["failure policy"] == "pause" &&
        intp(order["allow partial fill"]) &&
        (order["allow partial fill"] == 0 ||
            order["allow partial fill"] == 1) &&
        member(({ "in transit", "settling", "blocked", "complete" }),
            order["status"]) >= 0 &&
        intp(order["sold quantity"]) && order["sold quantity"] >= 0 &&
        order["sold quantity"] <= order["quantity"] &&
        stringp(order["wait reason"]);

    if (ret && member(order, "quote id"))
    {
        ret = stringp(order["quote id"]) && sizeof(order["quote id"]);
    }
    if (ret && member(order, "pending quantity"))
    {
        ret = intp(order["pending quantity"]) &&
            order["pending quantity"] > 0 &&
            order["pending quantity"] <=
                order["quantity"] - order["sold quantity"];
    }
    if (ret && order["status"] == "settling")
    {
        ret = member(order, "quote id") &&
            member(order, "pending quantity");
    }
    if (ret && order["status"] != "settling")
    {
        ret = !member(order, "pending quantity");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validJourney(mapping journey, mapping vehicleIds)
{
    int ret = !mappingp(journey) || !sizeof(journey);

    if (mappingp(journey) && sizeof(journey))
    {
        ret = validJourneyFields(journey) &&
            validOptionalJourneyFields(journey) &&
            validJourneyEventData(journey);
        if (ret && member(journey, "hauling order"))
        {
            ret = validHaulingOrder(journey["hauling order"]) &&
                journey["hauling order"]["order id"] ==
                    journey["request id"];
        }
        if (ret && member(journey, "encounter rounds"))
        {
            ret = validJourneyRounds(journey);
        }
        if (ret && activeJourney(journey))
        {
            ret = objectp(vehicleIds[journey["vehicle id"]]);
        }
        if (ret && journey["status"] == "encounter")
        {
            ret = validTravelEventForRoute(journey["route info"],
                journey["event data"]);
        }
        if (ret && journey["status"] == "event resolved")
        {
            ret = validResolvedJourney(journey);
        }
    }
    return ret;
}

