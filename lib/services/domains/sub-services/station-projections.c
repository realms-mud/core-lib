//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int stationHasMappedSegment(string location, string section,
    string segment)
{
    int ret = 0;
    mapping anchors = member(Locations, location) &&
        mappingp(Locations[location]["unit station segment anchors"]) ?
        Locations[location]["unit station segment anchors"] : ([]);
    mixed segments = anchors[section];

    if (pointerp(segments))
    {
        ret = member(segments, segment) >= 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isAssignedStationProjectionWorker(object player,
    mapping henchmen, string location, string rosterId, string duty,
    string reference, string role)
{
    int ret = 0;
    object worker = objectp(player) && stringp(rosterId) ?
        player->getHenchmanById(rosterId) : 0;
    mapping localWorkers = mappingp(henchmen) &&
        mappingp(henchmen[location]) ? henchmen[location] : ([]);
    mapping assignment = objectp(worker) ?
        worker->dutyAssignment() : 0;

    if (objectp(worker) && member(localWorkers, rosterId) &&
        localWorkers[rosterId] == worker &&
        (!stringp(role) || worker->type() == role) &&
        mappingp(assignment) && assignment["duty"] == duty &&
        assignment["reference"] == reference)
    {
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping *getDomainStationProjectionsForPlayer(object player,
    string location, string segment)
{
    mapping *ret = ({});
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;
    object domainService = getService("domain");

    if (objectp(player) && stringp(location) && stringp(segment) &&
        mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) >= 0 &&
        mappingp(roster) && mappingp(roster["units"]) &&
        objectp(domainService))
    {
        mapping henchmen = player->getDomainHenchmenForService();

        foreach (string unitId, mapping unit in roster["units"])
        {
            mapping station = mappingp(unit) ? unit["station"] : 0;
            string section = mappingp(station) ? station["section"] : 0;
            if (domainService->validDomainCampaignUnit(holdings, location,
                unit, "stationed") &&
                stationHasMappedSegment(location, section, segment))
            {
                mapping blueprint =
                    domainService->getTroopBlueprint(unit["troop type"]);
                ret += ({ ([
                    "reference": "unit:" + unitId,
                    "name": "stationed formation",
                    "short": sprintf("Stationed formation of %s: %d.",
                        blueprint["name"], unit["strength"]),
                    "long": "This roster-backed formation is stationed at "
                        "this holding segment."
                ]) });

                string commanderId = unit["commander id"];
                if (stringp(commanderId) &&
                    isAssignedStationProjectionWorker(player, henchmen,
                        location, commanderId, "domain unit commander",
                        unitId, 0))
                {
                    object commander = player->getHenchmanById(commanderId);
                    ret += ({ ([
                        "reference": "commander:" + unitId,
                        "name": "posted unit commander",
                        "short": sprintf("%s is posted as this unit's "
                            "commander.", commander->short()),
                        "long": "This commander is assigned to the "
                            "stationed formation."
                    ]) });
                }
            }
        }

        mapping providers =
            domainService->getCommittedFixedEmplacementProvidersForPlayer(
                player, location);
        if (mappingp(providers))
        {
            foreach (string providerKey, mapping provider in providers)
            {
                mapping assignments = mappingp(provider) &&
                    mappingp(provider["assigned workers"]) ?
                    provider["assigned workers"] : ([]);
                if (mappingp(provider) && provider["segment"] == segment)
                {
                    foreach (string role, mixed rosterIds in assignments)
                    {
                        if (pointerp(rosterIds))
                        {
                            foreach (string rosterId in rosterIds)
                            {
                                if (isAssignedStationProjectionWorker(player,
                                    henchmen, location, rosterId,
                                    "fixed emplacement crew",
                                    provider["duty reference"], role))
                                {
                                    object worker =
                                        player->getHenchmanById(rosterId);
                                    ret += ({ ([
                                        "reference": "crew:" + providerKey +
                                            ":" + rosterId,
                                        "name": "posted emplacement crew",
                                        "short": sprintf("%s is assigned to "
                                            "the emplacement as %s.",
                                            worker->short(), role),
                                        "long": "This worker is roster-backed "
                                            "and assigned to a fixed "
                                            "emplacement at this segment."
                                    ]) });
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
