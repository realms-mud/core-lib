//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/due-work/offline-resource-sites.c";
virtual inherit "/lib/services/due-work/offline-domain-production.c";
virtual inherit "/lib/services/due-work/offline-hull-work.c";
virtual inherit "/lib/services/due-work/offline-vehicle-components.c";
virtual inherit
    "/lib/services/due-work/offline-holding-fleet-dispatches.c";

#define MAX_HULL_WORK_PER_OWNER 16

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyDueWorkValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyDueWorkValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyDueWorkValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping completeOfflineHullProject(mapping project,
    mapping domainData, mapping company, mapping trader, mixed *vehicles,
    string requestId)
{
    mapping ret = ([ "success": 0, "error": "" ]);
    mapping vehicleResult = createOfflineHullRecord(project, vehicles);

    if (vehicleResult["success"] &&
        releaseOfflineHullWorkers(domainData, project))
    {
        vehicles += ({ vehicleResult["record"] });
        project["status"] = "complete";
        project["completed"] = time();
        project["delivered vehicle"] =
            sprintf("%s hull %s", capitalize(project["blueprint"]),
                requestId);
        project["completion receipt"] = "hull-complete:" + requestId;
        project["delivered vehicle id"] = vehicleResult["record"]["id"];
        company["hull projects"][requestId] = project;
        trader["vehicles"] = vehicles;
        company["hull completion receipts"] =
            mappingp(company["hull completion receipts"]) ?
            company["hull completion receipts"] : ([]);
        company["hull completion receipts"][project["completion receipt"]] =
            vehicleResult["record"]["id"];
        ret["success"] = 1;
    }
    else
    {
        ret["error"] = sprintf("Hull completion %s could not be staged "
            "safely.", requestId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping processOfflineHullProjects(mapping domainData,
    mapping company, mapping trader)
{
    mapping ret = ([ "success": 1, "processed": 0, "error": "" ]);
    mapping projects = mappingp(company["hull projects"]) ?
        company["hull projects"] : ([]);
    mixed *vehicles = pointerp(trader["vehicles"]) ?
        trader["vehicles"] : ({});
    string *requestIds = sort_array(m_indices(projects),
        (: $1 > $2 :));
    int hullProcessed = 0;

    foreach (string requestId in requestIds)
    {
        mapping project = projects[requestId];
        if (!sizeof(ret["error"]) &&
            hullProcessed < MAX_HULL_WORK_PER_OWNER &&
            mappingp(project) && project["status"] == "in progress" &&
            intp(project["construction completion"]) &&
            project["construction completion"] <= time())
        {
            mapping result = completeOfflineHullProject(project, domainData,
                company, trader, vehicles, requestId);
            if (result["success"])
            {
                ret["processed"]++;
                hullProcessed++;
                vehicles = trader["vehicles"];
            }
            else
            {
                ret["success"] = 0;
                ret["error"] = result["error"];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int travelEncounterIsApplied(mapping journey)
{
    int ret = !member(journey, "encounter result");

    if (!ret && mappingp(journey["encounter result"]) &&
        pointerp(journey["encounter rounds"]))
    {
        int round = journey["encounter result"]["round"];
        foreach (mapping result in journey["encounter rounds"])
        {
            ret ||= mappingp(result) && result["round"] == round;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int processDueJourney(mapping company, int worldMinute)
{
    int ret = 0;
    mapping journey = mappingp(company["journey"]) ?
        company["journey"] : ([]);
    int dueJourney = intp(journey["arrival minute"]) &&
        worldMinute >= journey["arrival minute"] &&
        stringp(journey["request id"]) &&
        sizeof(journey["request id"]) &&
        ((journey["status"] == "departed") ||
            (journey["status"] == "event resolved" &&
                journey["continues"] == 1 &&
                travelEncounterIsApplied(journey)));

    if (dueJourney)
    {
        string operationId = "journey-ready:" + journey["request id"];
        journey["status"] = "ready";
        journey["arrival ready at"] = time();
        journey["arrival ready receipt"] = operationId;
        company["journey"] = journey;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping processSnapshot(mapping source, int worldMinute)
{
    mapping ret = ([
        "success": 0,
        "changed": 0,
        "processed": 0,
        "data": source + ([]),
        "error": ""
    ]);

    if (mappingp(source))
    {
        mapping data = copyDueWorkValue(source);
        mapping campaignWork = getService("domain")->
            processExpiredPvpCampaignsInSnapshot(data, time());
        int processed = campaignWork["processed"] +
            processOfflineResourceSites(data, time());
        mapping facilityProduction =
            processOfflineDomainFacilityWorkOrders(data, time());
        processed += facilityProduction["processed"];
        mapping domainResult = getService("domain")->
            processOfflineDomainProjects(data, time());
        mapping trader = mappingp(data["trader"]) ? data["trader"] : ([]);
        mapping company = mappingp(trader["company"]) ?
            trader["company"] : ([]);
        mapping componentResult = processOfflineVehicleComponents(trader,
            time());
        processed += componentResult["processed"];
        mapping dispatchResult = processOfflineHoldingFleetDispatches(
            trader, data["henchmen"], worldMinute);
        processed += dispatchResult["processed"];
        mapping hullResult = domainResult["success"] &&
            componentResult["success"] && dispatchResult["success"] ?
            processOfflineHullProjects(data, company, trader) :
            ([ "success": 0, "processed": 0,
                "error": !domainResult["success"] ? domainResult["error"] :
                    (!componentResult["success"] ?
                        componentResult["error"] : dispatchResult["error"])
            ]);
        processed += domainResult["processed"];
        processed += hullResult["processed"];

        if (hullResult["success"])
        {
            processed += processDueJourney(company, worldMinute);
            ret["success"] = 1;
            ret["changed"] = processed > 0 ||
                facilityProduction["changed"] || campaignWork["changed"];
            ret["processed"] = processed;
            ret["data"] = data;
        }
        else
        {
            ret["error"] = hullResult["error"];
        }
    }
    else
    {
        ret["success"] = 1;
    }
    return ret;
}
