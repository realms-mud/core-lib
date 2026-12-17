//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_RESOURCE_SITE_HOURS_PER_RUN 8
#define MAX_DOMAIN_PRODUCTION_CYCLES_PER_RUN 8
#define DOMAIN_MINE_RESERVE_CYCLES 12
#define DOMAIN_MINE_OUTPUT_PER_CYCLE 2
#define DOMAIN_MINE_STOCK_CAPACITY 24
#define DOMAIN_MINE_CYCLE_SECONDS 3600

private nosave mapping domainProductionCatchupScheduled = ([]);

/////////////////////////////////////////////////////////////////////////////
private nomask int hasCompletedMiningCompany(mapping holding, int now)
{
    int ret = 0;
    mapping upgrades = mappingp(holding["upgrades"]) ?
        holding["upgrades"] : ([]);

    foreach (string element, mapping upgrade in upgrades)
    {
        if (mappingp(upgrade) && upgrade["name"] == "mining company" &&
            intp(upgrade["construction completion"]) &&
            upgrade["construction completion"] <= now)
        {
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int miningCompanyIsOperational(mapping holding)
{
    int ret = 0;
    mapping upgrades = mappingp(holding["upgrades"]) ?
        holding["upgrades"] : ([]);

    foreach (string element, mapping upgrade in upgrades)
    {
        if (mappingp(upgrade) && upgrade["name"] == "mining company")
        {
            ret = !member(upgrade, "condition") ||
                (intp(upgrade["condition"]) &&
                    upgrade["condition"] > 0 &&
                    upgrade["condition"] <= 100);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int miningCompanyCompletionTime(mapping holding, int now)
{
    int ret = now;
    mapping upgrades = mappingp(holding["upgrades"]) ?
        holding["upgrades"] : ([]);

    foreach (string element, mapping upgrade in upgrades)
    {
        if (mappingp(upgrade) && upgrade["name"] == "mining company" &&
            intp(upgrade["construction completion"]))
        {
            ret = upgrade["construction completion"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping createMiningCompanyWorkOrder(string location,
    int completedAt)
{
    return ([
        "version": 1,
        "facility": "mining company",
        "source id": sprintf("%s:mining-company:ore-reserve-v1", location),
        "source": "finite ore reserve",
        "source total": DOMAIN_MINE_RESERVE_CYCLES,
        "source remaining": DOMAIN_MINE_RESERVE_CYCLES,
        "product":
            "/lib/instances/items/materials/metal-ores/iron.c",
        "stock": 0,
        "capacity": DOMAIN_MINE_STOCK_CAPACITY,
        "output per cycle": DOMAIN_MINE_OUTPUT_PER_CYCLE,
        "cycle seconds": DOMAIN_MINE_CYCLE_SECONDS,
        "last processed": completedAt,
        "assigned workers": ([ "miner": 0, "foreman": 0 ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int initializeMiningCompanyWorkOrder(mapping holding,
    string location, int now)
{
    int ret = 0;
    int completed = hasCompletedMiningCompany(holding, now);
    int completedAt = completed ?
        miningCompanyCompletionTime(holding, now) : now;

    if (completed)
    {
        if (!mappingp(holding["facility work orders"]))
        {
            holding["facility work orders"] = ([]);
        }

        mapping workOrders = holding["facility work orders"];
        if (!member(workOrders, "mining company"))
        {
            workOrders["mining company"] =
                createMiningCompanyWorkOrder(location, completedAt);
            ret = 1;
        }
        else if (mappingp(workOrders["mining company"]) &&
            workOrders["mining company"]["product"] == "metal")
        {
            workOrders["mining company"]["product"] =
                "/lib/instances/items/materials/metal-ores/iron.c";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int initializeDomainFacilityWorkOrders(mapping holdings,
    int now)
{
    int ret = 0;

    if (mappingp(holdings))
    {
        foreach (string location, mapping holding in holdings)
        {
            ret += initializeMiningCompanyWorkOrder(holding, location, now);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processDomainFacilityWorkOrder(mapping workOrder,
    int now, int isStaffed)
{
    int ret = 0;

    if (mappingp(workOrder) && intp(workOrder["last processed"]) &&
        intp(workOrder["cycle seconds"]) &&
        workOrder["cycle seconds"] > 0 &&
        intp(workOrder["source remaining"]) &&
        intp(workOrder["stock"]) &&
        intp(workOrder["capacity"]) &&
        intp(workOrder["output per cycle"]) &&
        workOrder["output per cycle"] > 0 &&
        now > workOrder["last processed"] && isStaffed &&
        workOrder["source remaining"] > 0 &&
        workOrder["stock"] < workOrder["capacity"])
    {
        int elapsed = now - workOrder["last processed"];
        int dueCycles = elapsed / workOrder["cycle seconds"];
        int capacityCycles = (workOrder["capacity"] -
            workOrder["stock"]) / workOrder["output per cycle"];
        int cycles = dueCycles;

        if (cycles > MAX_DOMAIN_PRODUCTION_CYCLES_PER_RUN)
        {
            cycles = MAX_DOMAIN_PRODUCTION_CYCLES_PER_RUN;
        }
        if (cycles > workOrder["source remaining"])
        {
            cycles = workOrder["source remaining"];
        }
        if (cycles > capacityCycles)
        {
            cycles = capacityCycles;
        }

        if (cycles > 0)
        {
            workOrder["source remaining"] -= cycles;
            workOrder["stock"] += cycles *
                workOrder["output per cycle"];
            workOrder["last processed"] += cycles *
                workOrder["cycle seconds"];
            ret = cycles;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processDomainResourceSiteWorkOrder(mapping workOrder,
    int now, int isStaffed)
{
    int ret = 0;

    if (mappingp(workOrder) && intp(workOrder["last processed"]) &&
        intp(workOrder["source remaining"]) &&
        intp(workOrder["quantity per hour"]) &&
        workOrder["quantity per hour"] > 0 &&
        intp(workOrder["stock"]) && intp(workOrder["capacity"]) &&
        now > workOrder["last processed"] && isStaffed &&
        workOrder["source remaining"] > 0 &&
        workOrder["stock"] < workOrder["capacity"])
    {
        int hours = (now - workOrder["last processed"]) / 3600;
        if (hours > MAX_RESOURCE_SITE_HOURS_PER_RUN)
        {
            hours = MAX_RESOURCE_SITE_HOURS_PER_RUN;
        }

        int quantity = hours * workOrder["quantity per hour"];
        int capacity = workOrder["capacity"] - workOrder["stock"];
        if (quantity > workOrder["source remaining"])
        {
            quantity = workOrder["source remaining"];
        }
        if (quantity > capacity)
        {
            quantity = capacity;
        }

        if (hours > 0 && quantity > 0)
        {
            workOrder["source remaining"] -= quantity;
            workOrder["stock"] += quantity;
            workOrder["last processed"] += hours * 3600;
            ret = quantity;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainFacilityWorkOrderHasBacklog(mapping workOrder,
    int now, int isStaffed)
{
    return mappingp(workOrder) && isStaffed &&
        intp(workOrder["last processed"]) &&
        intp(workOrder["cycle seconds"]) &&
        workOrder["cycle seconds"] > 0 &&
        intp(workOrder["source remaining"]) &&
        workOrder["source remaining"] > 0 &&
        intp(workOrder["stock"]) && intp(workOrder["capacity"]) &&
        workOrder["stock"] < workOrder["capacity"] &&
        now - workOrder["last processed"] >= workOrder["cycle seconds"];
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainResourceSiteWorkOrderHasBacklog(mapping workOrder,
    int now, int isStaffed)
{
    return mappingp(workOrder) && isStaffed &&
        intp(workOrder["last processed"]) &&
        intp(workOrder["source remaining"]) &&
        workOrder["source remaining"] > 0 &&
        intp(workOrder["quantity per hour"]) &&
        workOrder["quantity per hour"] > 0 &&
        intp(workOrder["stock"]) && intp(workOrder["capacity"]) &&
        workOrder["stock"] < workOrder["capacity"] &&
        now - workOrder["last processed"] >= 3600;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string domainFacilityWorkerDutyReference(string location)
{
    return sprintf("domain facility:%s:mining company", location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainFacilityWorkOrderIsStaffed(string location,
    mapping workOrder, mapping henchmen, object owner)
{
    int ret = mappingp(workOrder) &&
        mappingp(workOrder["assigned workers"]) &&
        mappingp(henchmen[location]) && objectp(owner);

    if (ret)
    {
        string minerId = workOrder["assigned workers"]["miner"];
        string foremanId = workOrder["assigned workers"]["foreman"];
        object miner = stringp(minerId) ?
            owner->getHenchmanById(minerId) : 0;
        object foreman = stringp(foremanId) ?
            owner->getHenchmanById(foremanId) : 0;
        mapping minerDuty = objectp(miner) ? miner->dutyAssignment() : 0;
        mapping foremanDuty = objectp(foreman) ?
            foreman->dutyAssignment() : 0;

        ret = stringp(minerId) && sizeof(minerId) &&
            stringp(foremanId) && sizeof(foremanId) &&
            minerId != foremanId && objectp(miner) && objectp(foreman) &&
            henchmen[location][minerId] == miner &&
            henchmen[location][foremanId] == foreman &&
            miner->type() == "miner" && foreman->type() == "foreman" &&
            mappingp(minerDuty) && mappingp(foremanDuty) &&
            minerDuty["duty"] == "facility work order" &&
            foremanDuty["duty"] == "facility work order" &&
            minerDuty["reference"] ==
                domainFacilityWorkerDutyReference(location) &&
            foremanDuty["reference"] ==
                domainFacilityWorkerDutyReference(location);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string domainResourceSiteDutyReference(string siteIdentity)
{
    return "resource site:" + siteIdentity;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainResourceSiteWorkOrderIsStaffed(string location,
    string siteIdentity, mapping workOrder, mapping henchmen, object owner)
{
    int ret = mappingp(workOrder) &&
        mappingp(workOrder["assigned workers"]) &&
        mappingp(henchmen[location]) && objectp(owner);

    if (ret)
    {
        string role = workOrder["worker role"];
        string workerId = workOrder["assigned workers"][role];
        string foremanId = workOrder["assigned workers"]["foreman"];
        object worker = stringp(workerId) ?
            owner->getHenchmanById(workerId) : 0;
        object foreman = stringp(foremanId) ?
            owner->getHenchmanById(foremanId) : 0;
        mapping workerDuty =
            objectp(worker) ? worker->dutyAssignment() : 0;
        mapping foremanDuty =
            objectp(foreman) ? foreman->dutyAssignment() : 0;
        string reference =
            domainResourceSiteDutyReference(siteIdentity);

        ret = stringp(role) && stringp(workerId) && sizeof(workerId) &&
            stringp(foremanId) && sizeof(foremanId) &&
            workerId != foremanId && objectp(worker) && objectp(foreman) &&
            henchmen[location][workerId] == worker &&
            henchmen[location][foremanId] == foreman &&
            worker->type() == role && foreman->type() == "foreman" &&
            mappingp(workerDuty) && mappingp(foremanDuty) &&
            workerDuty["duty"] == "harvest site" &&
            foremanDuty["duty"] == "harvest site" &&
            workerDuty["reference"] == reference &&
            foremanDuty["reference"] == reference;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void processFacilityOrder(mapping summary, string location,
    mapping holding, mapping workOrder, mapping henchmen, object owner,
    int now)
{
    int previousCursor = workOrder["last processed"];
    int previousStock = workOrder["stock"];
    int previousReserve = workOrder["source remaining"];
    int staffed = domainFacilityWorkOrderIsStaffed(location, workOrder,
        henchmen, owner);

    if (miningCompanyIsOperational(holding))
    {
        summary["processed"] += processDomainFacilityWorkOrder(workOrder,
            now, staffed);
        summary["backlog"] ||= domainFacilityWorkOrderHasBacklog(workOrder,
            now, staffed);
    }
    else if (workOrder["last processed"] < now)
    {
        workOrder["last processed"] = now;
    }
    summary["changed"] ||= previousCursor != workOrder["last processed"] ||
        previousStock != workOrder["stock"] ||
        previousReserve != workOrder["source remaining"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask void processResourceSiteOrders(mapping summary,
    string location, mapping workOrders, mapping henchmen, object owner,
    int now)
{
    foreach (string siteIdentity, mapping workOrder in workOrders)
    {
        int previousCursor = workOrder["last processed"];
        int previousStock = workOrder["stock"];
        int previousReserve = workOrder["source remaining"];
        int staffed = domainResourceSiteWorkOrderIsStaffed(location,
            siteIdentity, workOrder, henchmen, owner);

        summary["processed"] += processDomainResourceSiteWorkOrder(
            workOrder, now, staffed);
        summary["changed"] ||= previousCursor !=
            workOrder["last processed"] ||
            previousStock != workOrder["stock"] ||
            previousReserve != workOrder["source remaining"];
        summary["backlog"] ||= domainResourceSiteWorkOrderHasBacklog(
            workOrder, now, staffed);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping reconcileDomainProduction(mapping holdings,
    mapping henchmen, object owner, int now)
{
    mapping ret = ([ "processed": 0, "changed": 0, "backlog": 0 ]);

    if (mappingp(holdings) && mappingp(henchmen) && objectp(owner))
    {
        ret["changed"] = initializeDomainFacilityWorkOrders(holdings, now) >
            0;
        foreach (string location, mapping holding in holdings)
        {
            mapping workOrders = holding["facility work orders"];
            if (mappingp(workOrders) &&
                mappingp(workOrders["mining company"]))
            {
                processFacilityOrder(ret, location, holding,
                    workOrders["mining company"], henchmen, owner, now);
            }

            mapping siteOrders = holding["resource site work orders"];
            if (mappingp(siteOrders))
            {
                processResourceSiteOrders(ret, location, siteOrders,
                    henchmen, owner, now);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int reconcileDomainProductionForPlayer(object player,
    int persist)
{
    int processed = 0;
    if (objectp(player))
    {
        mapping result = reconcileDomainProduction(
            player->getDomainHoldingsForService(),
            player->getDomainHenchmenForService(), player, time());
        if (mappingp(result))
        {
            processed = result["processed"];
            if (persist && result["changed"])
            {
                player->persistDomainFacilityStateForService();
            }
            if (result["backlog"] &&
                !member(domainProductionCatchupScheduled, player))
            {
                domainProductionCatchupScheduled[player] = 1;
                call_out("continueDomainProductionForPlayer", 1, player);
            }
        }
    }
    return processed;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void continueDomainProductionForPlayer(object player)
{
    if (member(domainProductionCatchupScheduled, player))
    {
        m_delete(domainProductionCatchupScheduled, player);
        reconcileDomainProductionForPlayer(player, 1);
    }
}
