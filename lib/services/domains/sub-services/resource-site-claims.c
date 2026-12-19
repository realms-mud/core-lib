//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#include "/lib/include/inventory.h"

#define LEGACY_RESOURCE_SITE_CYCLE_SECONDS (60 * 60)

virtual inherit "/lib/services/domains/sub-services/core.c";

private nosave object resourceSiteDataAccess;

public nomask int domainPendingProjectReferencesWorker(mapping holdings,
    string rosterId);

/////////////////////////////////////////////////////////////////////////////
private nomask object getResourceSiteDataAccess()
{
    if (!objectp(resourceSiteDataAccess))
    {
        resourceSiteDataAccess =
            clone_object("/lib/modules/secure/dataAccess.c");
    }
    return resourceSiteDataAccess;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyResourceSiteValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyResourceSiteValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyResourceSiteValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void setResourceSiteToolRequirement(mapping workOrder,
    mapping site)
{
    workOrder["tool requirement configured"] = 1;
    if (member(site, "required equipment"))
    {
        workOrder["required equipment"] =
            copyResourceSiteValue(site["required equipment"]);
    }
    else
    {
        m_delete(workOrder, "required equipment");
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canCaptureResourceSite(object player)
{
    string research =
        "/lib/instances/research/domains/holdings/basicHoldings.c";
    return objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(research);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isResourceSiteClaimed(object player, string siteIdentity)
{
    int ret = 0;
    if (objectp(player) && stringp(siteIdentity) &&
        sizeof(siteIdentity) &&
        function_exists("getPlayerResourceSiteClaimOwner", player))
    {
        ret = stringp(player->getPlayerResourceSiteClaimOwner(
            siteIdentity));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resourceSiteWorkOrderForPlayer(object player,
    string siteIdentity)
{
    mapping ret = 0;
    int matches = 0;
    mapping holdings = objectp(player) &&
        function_exists("getDomainHoldingsForService", player) ?
        player->getDomainHoldingsForService() : 0;

    if (mappingp(holdings))
    {
        foreach (string location, mapping holding in holdings)
        {
            if (mappingp(holding) &&
                mappingp(holding["resource site work orders"]) &&
                mappingp(holding["resource site work orders"][siteIdentity]))
            {
                ret = holding["resource site work orders"][siteIdentity];
                matches++;
            }
        }
    }
    if (matches != 1)
    {
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int consumeManualHarvestReserveForPlayer(object harvester,
    mapping site)
{
    int ret = 0;
    if (objectp(harvester) && mappingp(site) &&
        stringp(site["site identity"]) && stringp(site["resource id"]) &&
        function_exists("getPlayerResourceSiteClaimOwner", harvester))
    {
        string ownerName = harvester->getPlayerResourceSiteClaimOwner(
            site["site identity"]);

        if (stringp(ownerName) && sizeof(ownerName))
        {
            object owner = stringp(harvester->RealName()) &&
                lower_case(ownerName) == lower_case(harvester->RealName()) ?
                harvester : findPlayer(ownerName);

            if (objectp(owner))
            {
                mapping workOrder = resourceSiteWorkOrderForPlayer(owner,
                    site["site identity"]);
                if (mappingp(workOrder) &&
                    workOrder["site identity"] == site["site identity"] &&
                    workOrder["resource id"] == site["resource id"] &&
                    intp(workOrder["source remaining"]) &&
                    workOrder["source remaining"] > 0 &&
                    function_exists("snapshotDomainDataForService", owner) &&
                    function_exists("savePlayerDomains", owner) &&
                    function_exists("Name", owner))
                {
                    int previousReserve = workOrder["source remaining"];
                    workOrder["source remaining"]--;
                    mixed saveError = catch(owner->savePlayerDomains(
                        owner->Name(), owner->snapshotDomainDataForService());
                        nolog);
                    if (saveError)
                    {
                        workOrder["source remaining"] = previousReserve;
                        raise_error(sprintf("Could not save the resource "
                            "site reserve; no resource was harvested: %O\n",
                            saveError));
                    }
                    else
                    {
                        ret = 1;
                    }
                }
                else
                {
                    ret = 0;
                }
            }
            else
            {
                ret = getResourceSiteDataAccess()->
                    consumeResourceSiteReserveForManualHarvest(
                        site["site identity"], site["resource id"]);
            }
        }
        else
        {
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validResourceSiteSeasons(mapping site)
{
    int ret = !member(site, "seasons");

    if (!ret && pointerp(site["seasons"]) && sizeof(site["seasons"]))
    {
        ret = 1;
        foreach (mixed season in site["seasons"])
        {
            ret &&= stringp(season) &&
                member(({ "spring", "summer", "autumn", "winter" }),
                    season) >= 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validResourceSiteClaim(mapping holdings, object player,
    string location, mapping site)
{
    string *locations = objectp(player) &&
        function_exists("getPlayerHoldingLocations", player) ?
        player->getPlayerHoldingLocations() : ({});

    return objectp(player) && mappingp(holdings) &&
        member(holdings, location) &&
        member(locations, location) >= 0 && mappingp(site) &&
        canCaptureResourceSite(player) &&
        stringp(site["site identity"]) &&
        sizeof(site["site identity"]) <= 512 &&
        stringp(site["resource id"]) && sizeof(site["resource id"]) &&
        stringp(site["site key"]) && sizeof(site["site key"]) &&
        stringp(site["product"]) && sizeof(site["product"]) &&
        stringp(site["worker role"]) && sizeof(site["worker role"]) &&
        intp(site["reserve"]) && site["reserve"] > 0 &&
        (intp(site["output per cycle"]) &&
            site["output per cycle"] > 0 ||
            intp(site["quantity per hour"]) &&
            site["quantity per hour"] > 0) &&
        (!member(site, "cycle seconds") ||
            intp(site["cycle seconds"]) && site["cycle seconds"] > 0) &&
        intp(site["capacity"]) && site["capacity"] > 0 &&
        validResourceSiteSeasons(site) &&
        stringp(player->RealName()) &&
        function_exists("snapshotDomainDataForService", player) &&
        function_exists("claimPlayerResourceSite", player);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping createResourceSiteWorkOrder(mapping site)
{
    object environmentService = getService("environment");
    mapping ret = ([
        "version": 1,
        "site identity": site["site identity"],
        "site key": site["site key"],
        "resource id": site["resource id"],
        "resource name": site["resource name"],
        "region identity": site["region identity"],
        "coordinates": site["coordinates"],
        "product": site["product"],
        "worker role": site["worker role"],
        "source total": site["reserve"],
        "source remaining": site["reserve"],
        "output per cycle": member(site, "output per cycle") &&
            intp(site["output per cycle"]) ?
            site["output per cycle"] : site["quantity per hour"],
        "cycle seconds": member(site, "cycle seconds") &&
            intp(site["cycle seconds"]) ?
            site["cycle seconds"] :
            LEGACY_RESOURCE_SITE_CYCLE_SECONDS,
        "stock": 0,
        "capacity": site["capacity"],
        "last processed": time(),
        "assigned workers": ([
            site["worker role"]: 0,
            "foreman": 0
        ])
    ]);
    setResourceSiteToolRequirement(ret, site);
    if (pointerp(site["seasons"]) && sizeof(site["seasons"]))
    {
        if (!objectp(environmentService) ||
            !function_exists("worldMinute", environmentService))
        {
            raise_error("Could not initialize seasonal resource site clock.\n");
        }
        ret["seasons"] = site["seasons"] + ({});
        ret["last processed world minute"] =
            environmentService->worldMinute();
        ret["seasonal cycle progress"] = 0;
    }
    if (intp(site["quantity per hour"]))
    {
        ret["quantity per hour"] = site["quantity per hour"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void resetResourceSiteProductionClock(mapping workOrder)
{
    workOrder["last processed"] = time();
    if (pointerp(workOrder["seasons"]) && sizeof(workOrder["seasons"]))
    {
        object environmentService = getService("environment");
        if (!objectp(environmentService) ||
            !function_exists("worldMinute", environmentService))
        {
            raise_error("Could not reset seasonal resource site clock.\n");
        }
        workOrder["last processed world minute"] =
            environmentService->worldMinute();
        workOrder["seasonal cycle progress"] = 0;
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restartPausedResourceSiteProductionClock(
    mapping workOrder)
{
    workOrder["last processed"] = time();
    if (pointerp(workOrder["seasons"]) && sizeof(workOrder["seasons"]))
    {
        object environmentService = getService("environment");
        if (!objectp(environmentService) ||
            !function_exists("worldMinute", environmentService))
        {
            raise_error("Could not restart seasonal resource site clock.\n");
        }
        workOrder["last processed world minute"] =
            environmentService->worldMinute();
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int claimResourceSite(mapping holdings, object player,
    string location, mapping site)
{
    int ret = 0;
    if (validResourceSiteClaim(holdings, player, location, site))
    {
        if (!mappingp(holdings[location]["resource site work orders"]))
        {
            holdings[location]["resource site work orders"] = ([]);
        }

        mapping orders = holdings[location]["resource site work orders"];
        string identity = site["site identity"];
        mapping previous = member(orders, identity) ?
            copyResourceSiteValue(orders[identity]) : 0;
        int existed = mappingp(previous);
        mapping order = existed ? copyResourceSiteValue(previous) :
            createResourceSiteWorkOrder(site);
        setResourceSiteToolRequirement(order, site);
        orders[identity] = order;
        mapping snapshot = player->snapshotDomainDataForService();
        if (player->claimPlayerResourceSite(player->RealName(), identity,
            site["resource id"], location, snapshot))
        {
            ret = 1;
        }
        else if (!existed)
        {
            m_delete(orders, identity);
            if (!sizeof(orders))
            {
                m_delete(holdings[location],
                    "resource site work orders");
            }
        }
        else
        {
            orders[identity] = previous;
        }
    }
    return ret;
}

private nomask string resourceSiteDutyReference(string siteIdentity)
{
    return "resource site:" + siteIdentity;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string resourceSiteWorkerSlot(mapping workOrder,
    object worker)
{
    string workerRole = objectp(worker) ? worker->type() : 0;
    return workerRole == workOrder["worker role"] ? workerRole :
        (workerRole == "foreman" ? "foreman" : 0);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteWorkerMatches(mapping holdings,
    mapping henchmen, string location, string rosterId, mapping workOrder,
    object worker, string slot)
{
    return mappingp(workOrder["assigned workers"]) && stringp(slot) &&
        workOrder["source remaining"] > 0 &&
        workOrder["stock"] < workOrder["capacity"] &&
        mappingp(henchmen[location]) &&
        member(henchmen[location], rosterId) &&
        henchmen[location][rosterId] == worker;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteWorkerIsAssigned(object worker,
    mapping workOrder, string rosterId, string reference, string slot)
{
    mapping duty = objectp(worker) ? worker->dutyAssignment() : 0;
    return workOrder["assigned workers"][slot] == rosterId &&
        mappingp(duty) && duty["duty"] == "harvest site" &&
        duty["reference"] == reference;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteWorkerCanBeAssigned(mapping holdings,
    mapping workOrder, object worker, string rosterId, string slot)
{
    int ret = stringp(slot) &&
        !stringp(workOrder["assigned workers"][slot]) &&
        objectp(worker) && worker->activity() == "idle" &&
        !mappingp(worker->dutyAssignment()) &&
        !domainPendingProjectReferencesWorker(holdings, rosterId);

    if (ret)
    {
        foreach (string assignedRole, string otherId
            in workOrder["assigned workers"])
        {
            ret &&= otherId != rosterId;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteItemIsEquipment(object item)
{
    return objectp(item) &&
        member(inherit_list(item), "/lib/items/equipment.c") >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteEquipmentMatchesType(object item,
    string type)
{
    int ret = objectp(item) &&
        (item->query("weapon type") == type ||
            item->query("armor type") == type ||
            item->query("instrument type") == type ||
            item->query("crafting tool") == type);

    if (objectp(item) && !ret)
    {
        object materials = getService("materials");
        ret = objectp(materials) &&
            member(materials->slotsUsedByItemMask(
                item->query("equipment locations")), type) >= 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteEquipmentMatchesRequirement(object item,
    mapping requirement)
{
    int ret = objectp(item) && mappingp(requirement);
    object materials = getService("materials");

    if (ret && member(requirement, "slot"))
    {
        ret = objectp(materials) &&
            member(materials->slotsUsedByItemMask(
                item->query("equipment locations")),
                requirement["slot"]) >= 0;
    }
    foreach (string field in ({ "blueprint", "type" }))
    {
        if (ret && member(requirement, field))
        {
            mixed configured = requirement[field];
            string *values = pointerp(configured) ? configured :
                ({ configured });
            int matches = 0;
            foreach (string value in values)
            {
                matches ||= field == "blueprint" ?
                    item->query("blueprint") == value :
                    resourceSiteEquipmentMatchesType(item, value);
            }
            ret &&= matches;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteEquipmentMatches(object item,
    mixed requirement)
{
    int ret = 0;

    if (mappingp(requirement))
    {
        ret = resourceSiteEquipmentMatchesRequirement(item, requirement);
    }
    else if (pointerp(requirement) && sizeof(requirement))
    {
        if (mappingp(requirement[0]))
        {
            ret = 1;
            foreach (mapping subRequirement in requirement)
            {
                ret &&= resourceSiteEquipmentMatchesRequirement(item,
                    subRequirement);
            }
        }
        else
        {
            foreach (string type in requirement)
            {
                ret ||= resourceSiteEquipmentMatchesType(item, type);
            }
        }
    }
    else if (stringp(requirement))
    {
        ret = resourceSiteEquipmentMatchesType(item, requirement);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteWorkerHasRequiredEquipment(
    mapping workOrder, object worker)
{
    int ret = mappingp(workOrder) &&
        workOrder["tool requirement configured"] == 1 &&
        objectp(worker);

    if (ret && member(workOrder, "required equipment"))
    {
        mixed requirement = workOrder["required equipment"];
        if (mappingp(requirement))
        {
            ret = worker->usingEquipmentMatching(requirement);
        }
        else if (pointerp(requirement) && sizeof(requirement) &&
            mappingp(requirement[0]))
        {
            foreach (mapping subRequirement in requirement)
            {
                ret &&= worker->usingEquipmentMatching(subRequirement);
            }
        }
        else if (pointerp(requirement))
        {
            ret = 0;
            foreach (string type in requirement)
            {
                ret ||= worker->usingEquipmentOfType(type);
            }
        }
        else if (stringp(requirement))
        {
            ret = worker->usingEquipmentOfType(requirement);
        }
        else
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistResourceSiteToolState(object player)
{
    int ret = 0;
    if (objectp(player) &&
        function_exists("persistPlayerState", player))
    {
        mixed saveError = catch(ret = player->persistPlayerState(({}));
            nolog);
        if (saveError)
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resourceSiteWorkOrderSnapshot(mapping holdings,
    string location, string siteIdentity)
{
    mapping ret = 0;
    if (mappingp(holdings[location]
        ["resource site work orders"]))
    {
        mapping workOrders = holdings[location]
            ["resource site work orders"];
        if (mappingp(workOrders[siteIdentity]))
        {
            ret = copyResourceSiteValue(workOrders[siteIdentity]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreResourceSiteWorkOrder(mapping holdings,
    string location, string siteIdentity, mapping snapshot)
{
    if (mappingp(holdings[location]
        ["resource site work orders"]) && mappingp(snapshot))
    {
        holdings[location]["resource site work orders"][siteIdentity] =
            copyResourceSiteValue(snapshot);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping assignResourceSiteWorker(mapping holdings,
    mapping henchmen, object player, string location, string siteIdentity,
    string rosterId)
{
    mapping ret = ([ "success": 0, "changed": 0 ]);

    if (mappingp(holdings) && member(holdings, location) &&
        mappingp(henchmen) && mappingp(holdings[location]
            ["resource site work orders"]) &&
        mappingp(holdings[location]["resource site work orders"]
            [siteIdentity]) && stringp(rosterId) && sizeof(rosterId) &&
        objectp(player))
    {
        mapping workOrder = holdings[location]
            ["resource site work orders"][siteIdentity];
        object worker = player->getHenchmanById(rosterId);
        string slot = resourceSiteWorkerSlot(workOrder, worker);
        string reference = resourceSiteDutyReference(siteIdentity);

        if (resourceSiteWorkerMatches(holdings, henchmen, location,
            rosterId, workOrder, worker, slot))
        {
            if (resourceSiteWorkerIsAssigned(worker, workOrder, rosterId,
                reference, slot))
            {
                ret["success"] = 1;
            }
            else if (resourceSiteWorkerCanBeAssigned(holdings, workOrder,
                worker, rosterId, slot) &&
                worker->assignDuty("harvest site", reference))
            {
                workOrder["assigned workers"][slot] = rosterId;
                resetResourceSiteProductionClock(workOrder);
                ret["success"] = 1;
                ret["changed"] = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseResourceSiteWorker(mapping holdings,
    mapping henchmen, object player, string location, string siteIdentity,
    string rosterId)
{
    int ret = 0;

    if (mappingp(holdings) && member(holdings, location) &&
        mappingp(henchmen) && mappingp(holdings[location]
            ["resource site work orders"]) &&
        mappingp(holdings[location]["resource site work orders"]
            [siteIdentity]) && stringp(rosterId) && objectp(player))
    {
        mapping workOrder =
            holdings[location]["resource site work orders"][siteIdentity];
        string role = workOrder["worker role"];
        object worker = player->getHenchmanById(rosterId);
        string slot = mappingp(workOrder["assigned workers"]) &&
            workOrder["assigned workers"][role] == rosterId ? role :
            (mappingp(workOrder["assigned workers"]) &&
                workOrder["assigned workers"]["foreman"] == rosterId ?
                "foreman" : 0);

        if (stringp(slot) && objectp(worker) &&
            mappingp(henchmen[location]) &&
            member(henchmen[location], rosterId) &&
            henchmen[location][rosterId] == worker &&
            worker->releaseDuty("harvest site",
                resourceSiteDutyReference(siteIdentity)))
        {
            workOrder["assigned workers"][slot] = 0;
            resetResourceSiteProductionClock(workOrder);
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerOwnsResourceSiteHolding(object player,
    string location)
{
    return objectp(player) &&
        member(player->getPlayerHoldingLocations(), location) > -1;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setResourceSiteProductionPausedForPlayer(object player,
    string location, string siteIdentity, int paused)
{
    int ret = 0;
    mapping holdings = objectp(player) &&
        function_exists("getDomainHoldingsForService", player) ?
        player->getDomainHoldingsForService() : 0;

    if (playerOwnsResourceSiteHolding(player, location) &&
        mappingp(holdings) && member(holdings, location) &&
        stringp(siteIdentity) && sizeof(siteIdentity) &&
        (paused == 0 || paused == 1) &&
        mappingp(holdings[location]["resource site work orders"]) &&
        mappingp(holdings[location]["resource site work orders"]
            [siteIdentity]) &&
        function_exists("persistDomainStockStateForService", player))
    {
        mapping workOrder = holdings[location]
            ["resource site work orders"][siteIdentity];
        int isPaused = workOrder["paused"] == 1;
        if (isPaused != paused)
        {
            mapping previous = copyResourceSiteValue(workOrder);
            mixed clockError = catch(
                restartPausedResourceSiteProductionClock(workOrder); nolog);
            if (!clockError)
            {
                workOrder["paused"] = paused;
                if (player->persistDomainStockStateForService())
                {
                    ret = 1;
                }
                else
                {
                    holdings[location]["resource site work orders"]
                        [siteIdentity] = previous;
                }
            }
            else
            {
                holdings[location]["resource site work orders"]
                    [siteIdentity] = previous;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignHenchmanToResourceSiteForPlayer(object player,
    string location, string siteIdentity, string rosterId)
{
    int ret = 0;
    string requiredResearch =
        "/lib/instances/research/domains/tasks/basicTasks.c";
    if (playerOwnsResourceSiteHolding(player, location) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch))
    {
        mapping result = assignResourceSiteWorker(
            player->getDomainHoldingsForService(),
            player->getDomainHenchmenForService(), player, location,
            siteIdentity, rosterId);
        ret = mappingp(result) && result["success"];
        if (ret && result["changed"])
        {
            player->persistDomainFacilityStateForService();
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resourceSiteToolTransferNeedsReconnect(object player)
{
    int ret = objectp(player) &&
        function_exists("domainStorehouseTransferNeedsReconnect", player) &&
        player->domainStorehouseTransferNeedsReconnect();
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreResourceSiteToolsToOwner(object player,
    object worker, mapping *toolStates, object *previouslyEquipped)
{
    foreach (mapping state in toolStates)
    {
        object item = state["item"];
        if (objectp(item))
        {
            if (objectp(worker) && worker->isEquipped(item))
            {
                worker->unequip(item, Silently);
            }
            if (stringp(state["marker"]))
            {
                item->set("resource site provision id", state["marker"]);
            }
            else
            {
                item->unset("resource site provision id");
            }
            move_object(item, player);
            if (state["was equipped"] && !player->isEquipped(item))
            {
                player->equip(item);
            }
        }
    }
    if (objectp(worker))
    {
        foreach (object previousItem in previouslyEquipped)
        {
            if (objectp(previousItem) && !worker->isEquipped(previousItem))
            {
                worker->equip(previousItem);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int provisionHenchmanForResourceSiteForPlayer(
    object player, string location, string siteIdentity, string rosterId)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;

    if (playerOwnsResourceSiteHolding(player, location) &&
        !resourceSiteToolTransferNeedsReconnect(player) &&
        stringp(siteIdentity) && stringp(rosterId) &&
        mappingp(holdings[location]["resource site work orders"]) &&
        mappingp(holdings[location]["resource site work orders"]
            [siteIdentity]))
    {
        mapping workOrder = holdings[location]
            ["resource site work orders"][siteIdentity];
        object worker = player->getHenchmanById(rosterId);
        string role = workOrder["worker role"];
        mapping duty = objectp(worker) ? worker->dutyAssignment() : 0;
        if (objectp(worker))
        {
            getService("dueWork")->
                domainResourceSiteWorkerHasRequiredEquipment(workOrder,
                    worker);
        }
        mixed requirement = workOrder["required equipment"];

        if (workOrder["tool requirement configured"] == 1 &&
            member(workOrder, "required equipment") &&
            workOrder["assigned workers"][role] == rosterId &&
            objectp(worker) && worker->type() == role &&
            mappingp(duty) && duty["duty"] == "harvest site" &&
            duty["reference"] == resourceSiteDutyReference(siteIdentity) &&
            !resourceSiteWorkerHasRequiredEquipment(workOrder, worker) &&
            getService("limitor")->validLimitor(
                ([ "equipment": requirement ])))
        {
            object *items = ({});
            mapping *toolStates = ({});
            string *tokens = ({});
            mapping provisioned = mappingp(workOrder["provisioned tools"]) ?
                workOrder["provisioned tools"] : ([]);
            mixed existingTokens = provisioned[rosterId];
            int validTokens = 1;

            if (stringp(existingTokens))
            {
                tokens += ({ existingTokens });
            }
            else if (member(provisioned, rosterId))
            {
                if (pointerp(existingTokens) && sizeof(existingTokens))
                {
                    foreach (mixed token in existingTokens)
                    {
                        if (stringp(token))
                        {
                            tokens += ({ token });
                        }
                        else
                        {
                            validTokens = 0;
                        }
                    }
                }
                else
                {
                    validTokens = 0;
                }
            }

            if (validTokens && mappingp(requirement))
            {
                if (!worker->usingEquipmentMatching(requirement))
                {
                    foreach (object inventoryItem in all_inventory(player))
                    {
                        if (!sizeof(items) &&
                            resourceSiteItemIsEquipment(inventoryItem) &&
                            !stringp(inventoryItem->query(
                                "resource site provision id")) &&
                            resourceSiteEquipmentMatches(inventoryItem,
                                requirement))
                        {
                            items += ({ inventoryItem });
                        }
                    }
                }
            }
            else if (validTokens && pointerp(requirement) &&
                sizeof(requirement) && mappingp(requirement[0]))
            {
                foreach (mapping subRequirement in requirement)
                {
                    if (!worker->usingEquipmentMatching(subRequirement))
                    {
                        object matchingItem = 0;
                        foreach (object inventoryItem in all_inventory(player))
                        {
                            if (!objectp(matchingItem) &&
                                member(items, inventoryItem) < 0 &&
                                resourceSiteItemIsEquipment(inventoryItem) &&
                                !stringp(inventoryItem->query(
                                    "resource site provision id")) &&
                                resourceSiteEquipmentMatches(inventoryItem,
                                    subRequirement))
                            {
                                matchingItem = inventoryItem;
                            }
                        }
                        if (objectp(matchingItem))
                        {
                            items += ({ matchingItem });
                        }
                    }
                }
            }
            else if (validTokens &&
                !resourceSiteWorkerHasRequiredEquipment(workOrder, worker))
            {
                foreach (object inventoryItem in all_inventory(player))
                {
                    if (!sizeof(items) &&
                        resourceSiteItemIsEquipment(inventoryItem) &&
                        !stringp(inventoryItem->query(
                            "resource site provision id")) &&
                        resourceSiteEquipmentMatches(inventoryItem,
                            requirement))
                    {
                        items += ({ inventoryItem });
                    }
                }
            }

            if (validTokens && sizeof(items))
            {
                mapping original = resourceSiteWorkOrderSnapshot(holdings,
                    location, siteIdentity);
                object *previouslyEquipped = ({});
                foreach (object workerItem in all_inventory(worker))
                {
                    if (worker->isEquipped(workerItem))
                    {
                        previouslyEquipped += ({ workerItem });
                    }
                }

                int canTransfer = 1;
                foreach (object item in items)
                {
                    if (canTransfer)
                    {
                        mapping state = ([
                            "item": item,
                            "was equipped": player->isEquipped(item),
                            "marker": item->query(
                                "resource site provision id")
                        ]);
                        toolStates += ({ state });
                        if (state["was equipped"] &&
                            !player->unequip(item))
                        {
                            canTransfer = 0;
                        }
                        if (canTransfer)
                        {
                            move_object(item, worker);
                            string token = sprintf("%s|%s|%d|%d",
                                siteIdentity, rosterId, time(),
                                random(1000000000));
                            item->set("resource site provision id", token);
                            canTransfer = worker->equip(item);
                            if (canTransfer)
                            {
                                tokens += ({ token });
                            }
                        }
                    }
                }

                if (canTransfer &&
                    resourceSiteWorkerHasRequiredEquipment(workOrder, worker))
                {
                    provisioned[rosterId] = tokens;
                    workOrder["provisioned tools"] = provisioned;
                    ret = persistResourceSiteToolState(player);
                }
                if (!ret)
                {
                    restoreResourceSiteWorkOrder(holdings, location,
                        siteIdentity, original);
                    restoreResourceSiteToolsToOwner(player, worker,
                        toolStates, previouslyEquipped);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreProvisionedResourceSiteTools(object worker,
    mapping *toolStates);

/////////////////////////////////////////////////////////////////////////////
private nomask mapping returnProvisionedResourceSiteTool(object player,
    object worker, mapping workOrder, string rosterId)
{
    mapping ret = ([ "success": 1, "had tools": 0, "tools": ({}) ]);
    mapping provisioned = mappingp(workOrder["provisioned tools"]) ?
        workOrder["provisioned tools"] : ([]);
    mixed savedTokens = provisioned[rosterId];
    string *tokens = stringp(savedTokens) ? ({ savedTokens }) :
        (pointerp(savedTokens) ? savedTokens : ({}));
    object *items = ({});

    if (member(provisioned, rosterId))
    {
        if (!sizeof(tokens))
        {
            ret["success"] = 0;
        }
        else
        {
            foreach (mixed token in tokens)
            {
                object item = 0;
                if (stringp(token))
                {
                    foreach (object workerItem in all_inventory(worker))
                    {
                        if (!objectp(item) &&
                            workerItem->query(
                                "resource site provision id") == token)
                        {
                            item = workerItem;
                        }
                    }
                }
                if (objectp(item) && member(items, item) < 0)
                {
                    items += ({ item });
                }
                else
                {
                    ret["success"] = 0;
                }
            }

            if (ret["success"])
            {
                foreach (object item in items)
                {
                    mapping state = ([
                        "item": item,
                        "was equipped": worker->isEquipped(item),
                        "marker": item->query("resource site provision id")
                    ]);
                    ret["tools"] += ({ state });
                    if (state["was equipped"] && !worker->unequip(item))
                    {
                        ret["success"] = 0;
                    }
                    if (ret["success"])
                    {
                        item->unset("resource site provision id");
                        move_object(item, player);
                    }
                }
            }
            if (ret["success"])
            {
                ret["had tools"] = sizeof(items) > 0;
                m_delete(provisioned, rosterId);
                if (!sizeof(provisioned))
                {
                    m_delete(workOrder, "provisioned tools");
                }
            }
            else
            {
                restoreProvisionedResourceSiteTools(worker, ret["tools"]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreProvisionedResourceSiteTools(object worker,
    mapping *toolStates)
{
    foreach (mapping state in toolStates)
    {
        object item = state["item"];
        if (objectp(item))
        {
            move_object(item, worker);
            item->set("resource site provision id", state["marker"]);
            if (state["was equipped"] && !worker->isEquipped(item))
            {
                worker->equip(item);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int returnResourceSiteToolsForWorker(object player,
    string rosterId, object worker)
{
    int ret = objectp(player) && objectp(worker) &&
        stringp(rosterId) && sizeof(rosterId);
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;

    if (ret && mappingp(holdings))
    {
        foreach (string location, mapping holding in holdings)
        {
            mapping orders = holding["resource site work orders"];
            if (mappingp(orders))
            {
                foreach (string siteIdentity, mapping workOrder in orders)
                {
                    if (mappingp(workOrder) &&
                        mappingp(workOrder["provisioned tools"]) &&
                        member(workOrder["provisioned tools"], rosterId))
                    {
                        mapping state = returnProvisionedResourceSiteTool(
                            player, worker, workOrder, rosterId);
                        ret &&= state["success"];
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseHenchmanFromResourceSiteForPlayer(object player,
    string location, string siteIdentity, string rosterId)
{
    int ret = 0;
    if (playerOwnsResourceSiteHolding(player, location))
    {
        mapping holdings = player->getDomainHoldingsForService();
        mapping snapshot = resourceSiteWorkOrderSnapshot(holdings,
            location, siteIdentity);
        mapping workOrder = mappingp(snapshot) ?
            holdings[location]["resource site work orders"][siteIdentity] :
            0;
        object worker = objectp(player) ?
            player->getHenchmanById(rosterId) : 0;
        mapping toolState = mappingp(workOrder) && objectp(worker) ?
            returnProvisionedResourceSiteTool(player, worker, workOrder,
                rosterId) : ([ "success": 1, "had tools": 0, "tools": ({}) ]);

        if (mappingp(workOrder) && toolState["success"])
        {
            ret = releaseResourceSiteWorker(holdings,
                player->getDomainHenchmenForService(), player, location,
                siteIdentity, rosterId);
            if (ret)
            {
                ret = persistResourceSiteToolState(player);
            }
            if (!ret)
            {
                restoreResourceSiteWorkOrder(holdings, location,
                    siteIdentity, snapshot);
                if (objectp(worker) &&
                    !mappingp(worker->dutyAssignment()))
                {
                    worker->assignDuty("harvest site",
                        resourceSiteDutyReference(siteIdentity));
                }
                restoreProvisionedResourceSiteTools(worker,
                    toolState["tools"]);
            }
        }
    }
    return ret;
}
