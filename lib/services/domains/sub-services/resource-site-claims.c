//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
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
        intp(site["quantity per hour"]) && site["quantity per hour"] > 0 &&
        intp(site["capacity"]) && site["capacity"] > 0 &&
        stringp(player->RealName()) &&
        function_exists("snapshotDomainDataForService", player) &&
        function_exists("claimPlayerResourceSite", player);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping createResourceSiteWorkOrder(mapping site)
{
    return ([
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
        "quantity per hour": site["quantity per hour"],
        "stock": 0,
        "capacity": site["capacity"],
        "last processed": time(),
        "assigned workers": ([
            site["worker role"]: 0,
            "foreman": 0
        ])
    ]);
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
        mapping order = existed ? previous :
            createResourceSiteWorkOrder(site);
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
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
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
                workOrder["last processed"] = time();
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
            workOrder["last processed"] = time();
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
public nomask int releaseHenchmanFromResourceSiteForPlayer(object player,
    string location, string siteIdentity, string rosterId)
{
    int ret = 0;
    if (playerOwnsResourceSiteHolding(player, location))
    {
        ret = releaseResourceSiteWorker(player->getDomainHoldingsForService(),
            player->getDomainHenchmenForService(), player, location,
            siteIdentity, rosterId);
        if (ret)
        {
            player->persistDomainFacilityStateForService();
        }
    }
    return ret;
}
