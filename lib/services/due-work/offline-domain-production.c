//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/due-work/domain-production.c";

#define MAX_DOMAIN_FACILITY_ORDERS_PER_OWNER 64
#define RUN_INTERVAL 5

/////////////////////////////////////////////////////////////////////////////
private nomask int savedFacilityWorkerIsAssigned(mapping domainData,
    string location, string rosterId, string role)
{
    int ret = 0;
    mapping henchmen = mappingp(domainData["henchmen"]) ?
        domainData["henchmen"] : ([]);
    mapping workers = mappingp(henchmen[location]) ?
        henchmen[location] : ([]);

    if (member(workers, rosterId) && mappingp(workers[rosterId]))
    {
        mapping record = workers[rosterId];
        object worker = clone_object("/lib/realizations/henchman.c");
        mixed errors = 0;

        if (record["record version"] == 1 &&
            stringp(record["follower data"]))
        {
            errors = catch(worker->restoreFollowerData(
                record["follower data"]); nolog);
        }
        else
        {
            errors = "Invalid saved worker record.";
        }

        if (!errors)
        {
            mapping duty = worker->dutyAssignment();
            ret = worker->rosterId() == rosterId &&
                !worker->isHirelingExpired() &&
                worker->type() == role && mappingp(duty) &&
                duty["duty"] == "facility work order" &&
                duty["reference"] ==
                    sprintf("domain facility:%s:mining company",
                        location);
        }
        if (objectp(worker))
        {
            destruct(worker);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int savedFacilityWorkOrderIsStaffed(mapping domainData,
    string location, mapping workOrder)
{
    int ret = mappingp(workOrder) &&
        mappingp(workOrder["assigned workers"]);

    if (ret)
    {
        string minerId = workOrder["assigned workers"]["miner"];
        string foremanId = workOrder["assigned workers"]["foreman"];
        ret = stringp(minerId) && sizeof(minerId) &&
            stringp(foremanId) && sizeof(foremanId) &&
            minerId != foremanId &&
            savedFacilityWorkerIsAssigned(domainData, location, minerId,
                "miner") &&
            savedFacilityWorkerIsAssigned(domainData, location, foremanId,
                "foreman");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping *collectOfflineFacilityOrders(mapping holdings)
{
    mapping *ret = ({});
    string *locations = sort_array(m_indices(holdings), (: $1 > $2 :));

    foreach (string location in locations)
    {
        mapping workOrders = mappingp(holdings[location]
            ["facility work orders"]) ?
            holdings[location]["facility work orders"] : ([]);
        if (mappingp(workOrders["mining company"]))
        {
            ret += ({ ([ "location": location ]) });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping processOfflineFacilityOrderBatch(
    mapping domainData, mapping holdings, mapping *facilityOrders,
    int start, int count, int now)
{
    mapping ret = ([ "processed": 0, "changed": 0 ]);
    int totalOrders = sizeof(facilityOrders);

    for (int index = 0; index < count; index++)
    {
        string location =
            facilityOrders[(start + index) % totalOrders]["location"];
        mapping workOrder = holdings[location]
            ["facility work orders"]["mining company"];
        int previousCursor = workOrder["last processed"];
        int previousStock = workOrder["stock"];
        int previousReserve = workOrder["source remaining"];
        int staffed = savedFacilityWorkOrderIsStaffed(domainData, location,
            workOrder);

        if (miningCompanyIsOperational(holdings[location]))
        {
            ret["processed"] += processDomainFacilityWorkOrder(workOrder,
                now, staffed);
        }
        else if (workOrder["paused"] != 1 &&
            workOrder["last processed"] < now)
        {
            workOrder["last processed"] = now;
        }
        ret["changed"] ||= previousCursor != workOrder["last processed"] ||
            previousStock != workOrder["stock"] ||
            previousReserve != workOrder["source remaining"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping processOfflineDomainFacilityWorkOrders(
    mapping domainData, int now)
{
    mapping ret = ([ "processed": 0, "changed": 0 ]);
    mapping holdings = mappingp(domainData["holdings"]) ?
        domainData["holdings"] : ([]);
    int initialized = initializeDomainFacilityWorkOrders(holdings, now);
    mapping *facilityOrders = collectOfflineFacilityOrders(holdings);
    int totalOrders = sizeof(facilityOrders);

    ret["changed"] = initialized > 0;
    if (totalOrders > 0)
    {
        int start = (now / RUN_INTERVAL) % totalOrders;
        int count = totalOrders < MAX_DOMAIN_FACILITY_ORDERS_PER_OWNER ?
            totalOrders : MAX_DOMAIN_FACILITY_ORDERS_PER_OWNER;
        mapping batch = processOfflineFacilityOrderBatch(domainData,
            holdings, facilityOrders, start, count, now);
        ret["processed"] += batch["processed"];
        ret["changed"] ||= batch["changed"];
    }
    return ret;
}
