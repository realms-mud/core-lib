//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

private nosave object campaignDataAccess;

/////////////////////////////////////////////////////////////////////////////
protected nomask object getCampaignDataAccess()
{
    if (!objectp(campaignDataAccess))
    {
        campaignDataAccess =
            clone_object("/lib/modules/secure/dataAccess.c");
    }
    return campaignDataAccess;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int sameCampaignProvider(mapping first, mapping second)
{
    return mappingp(first) && mappingp(second) &&
        first["type"] == second["type"] &&
        first["holding"] == second["holding"] &&
        first["section"] == second["section"] &&
        first["blueprint"] == second["blueprint"];
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int campaignLocksHolding(mapping holdings, string location)
{
    return member(holdings, location) &&
        (stringp(holdings[location]["active domain campaign"]) ||
            stringp(holdings[location]["defending domain campaign"]) ||
            stringp(holdings[location]["active npc enclave campaign"]));
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int campaignHasPendingProjects(mapping holdings,
    string location)
{
    return member(holdings, location) &&
        mappingp(holdings[location]["pending projects"]) &&
        sizeof(holdings[location]["pending projects"]) > 0;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int campaignUnitIsValid(mapping holdings, string location,
    mapping unit, string requiredStatus)
{
    object service = getService("domain");
    return objectp(service) &&
        service->validDomainCampaignUnit(holdings, location, unit,
            requiredStatus);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int campaignUnitCanDefendAtSegment(object player,
    string location, mapping unit, string segment)
{
    int ret = 1;
    mapping station = mappingp(unit) ? unit["station"] : 0;
    mapping locationData = member(Locations, location) ?
        Locations[location] : 0;
    mapping anchors = mappingp(locationData) &&
        mappingp(locationData["unit station segment anchors"]) ?
        locationData["unit station segment anchors"] : 0;

    if (mappingp(station) && mappingp(anchors) &&
        member(anchors, station["section"]))
    {
        ret = 0;
        object region = objectp(player) ?
            player->getDomainRegion(location) : 0;
        string *segments = pointerp(anchors[station["section"]]) ?
            anchors[station["section"]] : ({});

        if (objectp(region) && stringp(segment) &&
            member(segments, segment) >= 0 &&
            region->isDomainSegment(segment) &&
            objectp(region->getEnvironment(segment)))
        {
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int campaignEdgeIsMapped(object region, string segment,
    string direction, string destination)
{
    mapping offsets = ([
        "north": ({ 0, 1 }),
        "south": ({ 0, -1 }),
        "east": ({ 1, 0 }),
        "west": ({ -1, 0 })
    ]);
    int ret = objectp(region) && stringp(segment) &&
        stringp(direction) && stringp(destination) &&
        member(offsets, direction) && region->isDomainSegment(segment) &&
        region->isDomainSegment(destination);

    if (ret)
    {
        int x = to_int(regreplace(segment, "x[0-9]+$", "", 1));
        int y = to_int(regreplace(segment, "^[0-9]+x", "", 1));
        int *offset = offsets[direction];
        ret = destination == sprintf("%dx%d", x + offset[0],
            y + offset[1]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int campaignEdgeIsOpen(object region, string segment,
    string direction, string destination)
{
    int ret = campaignEdgeIsMapped(region, segment, direction, destination);

    if (ret)
    {
        object room = region->getEnvironment(segment);
        object neighbor = region->getEnvironment(destination);
        mapping exits = objectp(room) ?
            room->getExitDirections()["default"] : 0;
        mapping reverseExits = objectp(neighbor) ?
            neighbor->getExitDirections()["default"] : 0;
        mapping reverseDirections = ([
            "north": "south",
            "south": "north",
            "east": "west",
            "west": "east"
        ]);
        mapping exit = mappingp(exits) && member(exits, direction) ?
            exits[direction] : 0;
        mapping reverseExit = mappingp(reverseExits) &&
            member(reverseExits, reverseDirections[direction]) ?
            reverseExits[reverseDirections[direction]] : 0;

        ret = mappingp(exit) && mappingp(reverseExit) &&
            exit["region"] == region &&
            reverseExit["region"] == region &&
            exit["destination"] == destination &&
            reverseExit["destination"] == segment;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int campaignEdgeIsTargetable(object region, mapping edge)
{
    int ret = mappingp(edge) &&
        campaignEdgeIsMapped(region, edge["segment"], edge["direction"],
            edge["destination"]);
    string action = mappingp(edge) && stringp(edge["edge action"]) ?
        edge["edge action"] : "damage";

    if (ret && action == "breach")
    {
        ret = function_exists("isCampaignBreachableEdge", region) &&
            region->isCampaignBreachableEdge(edge) &&
            !campaignEdgeIsOpen(region, edge["segment"],
                edge["direction"], edge["destination"]);
    }
    else if (ret && action == "damage")
    {
        ret = campaignEdgeIsOpen(region, edge["segment"],
            edge["direction"], edge["destination"]) &&
            !(function_exists("isCampaignBreachableEdge", region) &&
                region->isCampaignBreachableEdge(edge));
    }
    else
    {
        ret = 0;
    }
    return ret;
}
