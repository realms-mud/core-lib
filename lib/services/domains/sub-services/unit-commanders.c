//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCanCommandDomainForces(object player)
{
    string requiredResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    int ret = objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int unitCommanderIsAssignedElsewhere(object player,
    string rosterId, string location, string unitId)
{
    int ret = 0;
    mapping holdings = player->getDomainHoldingsForService();

    foreach (string holding in m_indices(holdings))
    {
        mapping roster =
            player->getDomainUnitRosterForService(holding);
        if (mappingp(roster) && mappingp(roster["units"]))
        {
            foreach (string otherUnitId, mapping unit in roster["units"])
            {
                if (mappingp(unit) && unit["commander id"] == rosterId &&
                    (holding != location || otherUnitId != unitId))
                {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int unitCommanderDutyMatches(object worker, string unitId)
{
    mapping duty = objectp(worker) ? worker->dutyAssignment() : 0;
    return mappingp(duty) &&
        duty["duty"] == "domain unit commander" &&
        duty["reference"] == unitId;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int unitCommanderIsRosteredAt(object player, string location,
    string rosterId, object worker)
{
    mapping henchmen = player->getDomainHenchmenForService();
    return objectp(player) && objectp(worker) && stringp(rosterId) &&
        mappingp(henchmen) && mappingp(henchmen[location]) &&
        member(henchmen[location], rosterId) &&
        henchmen[location][rosterId] == worker &&
        player->getHenchmanById(rosterId) == worker &&
        worker->rosterId() == rosterId &&
        worker->location() == location;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainUnitCommanderAssignmentIsOpen(object player,
    mapping holdings, string location, mapping unit)
{
    return objectp(player) && mappingp(holdings) &&
        member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) >= 0 &&
        mappingp(unit) && unit["status"] == "stationed" &&
        (!member(unit, "provider active") || unit["provider active"]) &&
        !stringp(holdings[location]["active domain campaign"]) &&
        !stringp(holdings[location]["defending domain campaign"]) &&
        !stringp(holdings[location]["active npc enclave campaign"]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainUnitStationingIsOpen(object player,
    mapping holdings, string location, mapping unit)
{
    return objectp(player) && mappingp(holdings) &&
        member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) >= 0 &&
        mappingp(unit) && unit["status"] == "stationed" &&
        (!member(unit, "provider active") || unit["provider active"]) &&
        !stringp(holdings[location]["active domain campaign"]) &&
        !stringp(holdings[location]["defending domain campaign"]) &&
        !stringp(holdings[location]["active npc enclave campaign"]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canAssignDomainUnitCommanderForPlayer(object player,
    string location, string unitId, string rosterId)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ? roster["units"][unitId] : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;

    if (playerCanCommandDomainForces(player) &&
        domainUnitCommanderAssignmentIsOpen(player, holdings, location,
        unit) && unitCommanderIsRosteredAt(player, location, rosterId,
            worker) && worker->activity() == "idle" &&
        !mappingp(worker->dutyAssignment()) &&
        !unitCommanderIsAssignedElsewhere(player, rosterId, location,
            unitId))
    {
        object domain = getService("domain");
        ret = objectp(domain) &&
            !domain->domainPendingProjectReferencesWorker(holdings,
                rosterId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping *getDomainUnitStationChoicesForPlayer(object player,
    string location, string unitId)
{
    mapping *ret = ({});
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ? roster["units"][unitId] : 0;
    object service = getService("domain");

    if (playerCanCommandDomainForces(player) &&
        domainUnitStationingIsOpen(player, holdings, location, unit) &&
        objectp(service) &&
        service->isCompletedDomainUnitProvider(holdings, location,
            unit["home provider"]))
    {
        ret = service->getAvailableDomainUnitStations(holdings, roster,
            location, unitId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int stationDomainUnitForPlayer(object player, string location,
    string unitId, mapping station)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ? roster["units"][unitId] : 0;
    mapping previousStation = mappingp(unit) &&
        mappingp(unit["station"]) ? unit["station"] + ([]) : 0;
    int previousRevision = mappingp(roster) &&
        intp(roster["revision"]) ? roster["revision"] : 0;
    object service = getService("domain");

    if (playerCanCommandDomainForces(player) &&
        domainUnitStationingIsOpen(player, holdings, location, unit) &&
        objectp(service) &&
        service->isCompletedDomainUnitProvider(holdings, location,
            unit["home provider"]) &&
        service->isCompletedDomainUnitProvider(holdings, location,
            station) &&
        service->canStationDomainUnit(roster, unitId, station) &&
        service->stationDomainUnit(roster, unitId, station))
    {
        ret = player->saveDomainCampaignSnapshotForService();
        if (!ret)
        {
            unit["station"] = previousStation;
            roster["revision"] = previousRevision;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getAssignedDomainUnitCommanderForPlayer(
    object player, string location, mapping unit)
{
    object ret = 0;
    string rosterId = mappingp(unit) ? unit["commander id"] : 0;
    string unitId = mappingp(unit) ? unit["unit id"] : 0;
    object worker = objectp(player) && stringp(rosterId) ?
        player->getHenchmanById(rosterId) : 0;

    if (stringp(unitId) && stringp(rosterId) &&
        unitCommanderIsRosteredAt(player, location, rosterId, worker) &&
        unitCommanderDutyMatches(worker, unitId) &&
        worker->activity() == "domain unit commander" &&
        !unitCommanderIsAssignedElsewhere(player, rosterId, location,
            unitId))
    {
        ret = worker;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removeHenchmanCommanderAssignmentsForPlayer(object player,
    string rosterId, object worker)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;

    if (mappingp(holdings) && stringp(rosterId) && sizeof(rosterId))
    {
        foreach (string location, mapping holding in holdings)
        {
            mapping roster =
                player->getDomainUnitRosterForService(location);
            int campaignActive =
                stringp(holding["active domain campaign"]) ||
                stringp(holding["defending domain campaign"]) ||
                stringp(holding["active npc enclave campaign"]);
            int rosterChanged = 0;

            if (mappingp(roster) && mappingp(roster["units"]))
            {
                foreach (string unitId, mapping unit in roster["units"])
                {
                    if (mappingp(unit) && unit["commander id"] == rosterId)
                    {
                        if (!campaignActive)
                        {
                            unit["commander id"] = 0;
                            rosterChanged = 1;
                        }
                        if (objectp(worker) &&
                            unitCommanderDutyMatches(worker, unitId))
                        {
                            worker->releaseDuty(
                                "domain unit commander", unitId);
                        }
                    }
                }
                if (rosterChanged)
                {
                    roster["revision"]++;
                    ret = 1;
                }
            }
        }
    }

    mapping duty = objectp(worker) ? worker->dutyAssignment() : 0;
    if (mappingp(duty) &&
        duty["duty"] == "domain unit commander")
    {
        worker->releaseDuty(duty["duty"], duty["reference"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int clearRemovedDomainUnitCommanderReferencesForPlayer(
    object player, string location)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;

    if (mappingp(holdings) && member(holdings, location) &&
        !stringp(holdings[location]["active domain campaign"]) &&
        !stringp(holdings[location]["defending domain campaign"]) &&
        !stringp(holdings[location]["active npc enclave campaign"]) &&
        mappingp(roster) && mappingp(roster["units"]))
    {
        foreach (string unitId, mapping unit in roster["units"])
        {
            if (mappingp(unit) && stringp(unit["commander id"]) &&
                !objectp(player->getHenchmanById(unit["commander id"])))
            {
                unit["commander id"] = 0;
                ret = 1;
            }
        }
        if (ret)
        {
            roster["revision"]++;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignDomainUnitCommanderForPlayer(object player,
    string location, string unitId, string rosterId)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ? roster["units"][unitId] : 0;
    string previousId = mappingp(unit) ? unit["commander id"] : 0;
    int previousRevision = mappingp(roster) &&
        intp(roster["revision"]) ? roster["revision"] : 0;
    object previousWorker = objectp(player) && stringp(previousId) ?
        player->getHenchmanById(previousId) : 0;
    object worker = objectp(player) && stringp(rosterId) ?
        player->getHenchmanById(rosterId) : 0;
    int releasedPrevious = 0;
    int assignedNew = 0;

    if (domainUnitCommanderAssignmentIsOpen(player, holdings, location,
        unit) && (stringp(rosterId) || stringp(previousId)) &&
        (!stringp(rosterId) ||
            canAssignDomainUnitCommanderForPlayer(player, location, unitId,
                rosterId)))
    {
        if (stringp(previousId) && objectp(previousWorker) &&
            unitCommanderDutyMatches(previousWorker, unitId))
        {
            releasedPrevious =
                previousWorker->releaseDuty("domain unit commander",
                    unitId);
        }
        else
        {
            releasedPrevious = 1;
        }

        if (releasedPrevious &&
            (!stringp(rosterId) ||
                (objectp(worker) &&
                    worker->assignDuty("domain unit commander", unitId))))
        {
            assignedNew = stringp(rosterId);
            unit["commander id"] = stringp(rosterId) ? rosterId : 0;
            roster["revision"] = previousRevision + 1;
            ret = player->saveDomainCampaignSnapshotForService();

            if (!ret)
            {
                unit["commander id"] = previousId;
                roster["revision"] = previousRevision;
                if (assignedNew && objectp(worker))
                {
                    worker->releaseDuty("domain unit commander", unitId);
                }
                if (stringp(previousId) && objectp(previousWorker) &&
                    releasedPrevious)
                {
                    previousWorker->assignDuty(
                        "domain unit commander", unitId);
                }
            }
        }
        else if (releasedPrevious && stringp(previousId) &&
            objectp(previousWorker))
        {
            previousWorker->assignDuty("domain unit commander", unitId);
        }
    }
    return ret;
}
