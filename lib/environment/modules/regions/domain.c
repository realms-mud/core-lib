//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/environment/modules/regions/core.c";

private mapping mapIcons = ([]);
private mapping authoredEdges = ([]);
private mapping campaignBreachableEdges = ([]);
private string authoredRegionPath;
private string DomainProjectionOwner;
private string DomainLocation;

/////////////////////////////////////////////////////////////////////////////
public nomask void setDomainProjectionOwner(string owner)
{
    DomainProjectionOwner = owner;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string domainProjectionOwner()
{
    return DomainProjectionOwner;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setDomainLocation(string location)
{
    DomainLocation = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string domainLocation()
{
    return DomainLocation;
}
/////////////////////////////////////////////////////////////////////////////
public nomask void setAuthoredRegionIdentity(string regionPath)
{
    if (stringp(regionPath) && strstr(regionPath, "/areas/") == 0 &&
        sizeof(regexp(({ regionPath }), "/region\\.c$")))
    {
        authoredRegionPath = regionPath;
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask string authoredRegionIdentity()
{
    return stringp(authoredRegionPath) ? authoredRegionPath :
        program_name(this_object());
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isDomainRegion()
{
    return sizeof(mapIcons) > 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *getDomainSegmentKeys()
{
    return sort_array(m_indices(mapIcons), (: $1 > $2 :));
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasDomainPlayerOccupants()
{
    int ret = 0;

    if (isDomainRegion())
    {
        foreach (string segment in getDomainSegmentKeys())
        {
            object room = this_object()->getEnvironment(segment);
            if (objectp(room))
            {
                foreach (object occupant in all_inventory(room))
                {
                    if (objectp(occupant) &&
                        function_exists("isRealizationOfPlayer", occupant) &&
                        occupant->isRealizationOfPlayer())
                    {
                        ret = 1;
                    }
                }
            }

        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isDomainSegment(string location)
{
    return member(mapIcons, location);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *getLayoutRow(string row)
{
    string colorString = 0;

    string *ret = regexplode(row, "(\x1b[^m]+m)*(\xe2..|.)(\x1b.0m|)") - 
        ({ "" });

    for (int i = 0; i < sizeof(ret); i++)
    {
        if (sizeof(regexp(({ ret[i] }), "\x1b[^m]+m")) &&
            !sizeof(regexp(({ ret[i] }), "\x1b.0m")))
        {
            colorString = regreplace(ret[i], "(\x1b[^m]+m).*$", "\\1", 1);
        }
        else if (colorString)
        {
            ret[i] = colorString + ret[i];
        }

        if (sizeof(regexp(({ ret[i] }), "\x1b.0m")))
        {
            colorString = 0;
        }
    }
    return ret + ({});
}

/////////////////////////////////////////////////////////////////////////////
private nomask void generateIconsForDomain(mapping domainInfo)
{
    mapIcons = ([]);
    authoredEdges = ([]);
    campaignBreachableEdges = ([]);

    if (member(domainInfo, "layout") && sizeof(domainInfo["layout"]))
    {
        int yDimension = sizeof(domainInfo["layout"]);
        int xDimension = 0;

        foreach (string row in domainInfo["layout"])
        {
            string *layoutRow = getLayoutRow(row);
            if (sizeof(layoutRow) > xDimension)
            {
                xDimension = sizeof(layoutRow);
            }
        }
        xDimension = ((xDimension + 2) / 3) * 3;

        for (int y = 0; y < yDimension; y += 3)
        {
            string *row0 = getLayoutRow(domainInfo["layout"][y]);
            string *row1 = (y + 1) < yDimension ?
                getLayoutRow(domainInfo["layout"][y + 1]) : ({});
            string *row2 = (y + 2) < yDimension ?
                getLayoutRow(domainInfo["layout"][y + 2]) : ({});

            for (int x = 0; x < xDimension; x += 3)
            {
                string *tileRow0 = ({ " ", " ", " " });
                string *tileRow1 = ({ " ", " ", " " });
                string *tileRow2 = ({ " ", " ", " " });

                for (int i = 0; i < 3; i++)
                {
                    if ((x + i) < sizeof(row0))
                    {
                        tileRow0[i] = row0[x + i];
                    }
                    if ((x + i) < sizeof(row1))
                    {
                        tileRow1[i] = row1[x + i];
                    }
                    if ((x + i) < sizeof(row2))
                    {
                        tileRow2[i] = row2[x + i];
                    }
                }

                mapIcons[sprintf("%dx%d", (x / 3) + domainInfo["x-offset"], 
                    ((yDimension - y) / 3) + domainInfo["y-offset"])] = ({
                    tileRow0, tileRow1, tileRow2
                });
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validCampaignBreachableEdge(mapping edge)
{
    mapping offsets = ([
        "north": ({ 0, 1 }),
        "south": ({ 0, -1 }),
        "east": ({ 1, 0 }),
        "west": ({ -1, 0 })
    ]);
    mapping reverseDirections = ([
        "north": "south",
        "south": "north",
        "east": "west",
        "west": "east"
    ]);
    int ret = mappingp(edge) && stringp(edge["segment"]) &&
        stringp(edge["direction"]) && stringp(edge["destination"]) &&
        member(offsets, edge["direction"]) &&
        isDomainSegment(edge["segment"]) &&
        isDomainSegment(edge["destination"]) &&
        member(authoredEdges, edge["segment"]) &&
        member(authoredEdges[edge["segment"]], edge["direction"]);

    if (ret)
    {
        int x = to_int(regreplace(edge["segment"], "x[0-9]+$", "", 1));
        int y = to_int(regreplace(edge["segment"], "^[0-9]+x", "", 1));
        int *offset = offsets[edge["direction"]];
        ret = edge["destination"] == sprintf("%dx%d",
            x + offset[0], y + offset[1]) &&
            member(authoredEdges, edge["destination"]) &&
            member(authoredEdges[edge["destination"]],
                reverseDirections[edge["direction"]]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void loadAuthoredDomain(string regionPath)
{
    object authoredRegion = load_object(regionPath);
    if (!objectp(authoredRegion) ||
        !function_exists("coordinateToMapping", authoredRegion))
    {
        raise_error(sprintf("Domain region: '%s' is not a valid authored "
            "region.\n", regionPath));
    }
    setAuthoredRegionIdentity(regionPath);

    MaxX = authoredRegion->xDimension();
    MaxY = authoredRegion->yDimension();
    RegionName = authoredRegion->regionName();
    RegionType = authoredRegion->regionType();
    grid = ([]);
    mapIcons = ([]);
    authoredEdges = ([]);
    campaignBreachableEdges = ([]);
    rooms = ({});
    entry = ({});

    mapping pathCoordinates = ([]);
    for (int x = 0; x < MaxX; x++)
    {
        grid[x] = ([]);
        for (int y = 0; y < MaxY; y++)
        {
            mapping sourceCell = authoredRegion->coordinateToMapping(x, y);
            string coordinate = sprintf("%dx%d", x, y);
            grid[x][y] = ([
                "x": x,
                "y": y,
                "room type": "none",
                "is placed": 0,
                "exits": ([]),
                "environment": 0
            ]);

            if (mappingp(sourceCell) && sourceCell["is placed"] &&
                objectp(sourceCell["environment"]))
            {
                string roomPath = program_name(sourceCell["environment"]);
                pathCoordinates[roomPath] = coordinate;
                grid[x][y]["room type"] = sourceCell["room type"];
                grid[x][y]["is placed"] = 1;
                grid[x][y]["room path"] = roomPath;
                if (sourceCell["room type"] == "entry")
                {
                    entry = ({ x, y });
                }
                mapIcons[coordinate] = ({
                    ({ " ", " ", " " }),
                    ({ " ", "#", " " }),
                    ({ " ", " ", " " })
                });
            }
        }
    }

    for (int x = 0; x < MaxX; x++)
    {
        for (int y = 0; y < MaxY; y++)
        {
            mapping cell = grid[x][y];
            if (cell["is placed"])
            {
                string roomPath = cell["room path"];
                object sourceRoom = load_object(roomPath);
                object domainRoom = clone_object(roomPath);
                mapping segmentExits = sourceRoom->getExitDirections();
                string coordinate = sprintf("%dx%d", x, y);
                authoredEdges[coordinate] = ([]);
                foreach (string state, mapping stateExits in segmentExits)
                {
                    foreach (string direction, mixed destination
                        in stateExits)
                    {
                        if (stringp(destination) &&
                            member(pathCoordinates, destination))
                        {
                            authoredEdges[coordinate][direction] = 1;
                        }
                    }
                }

                domainRoom->configureAuthoredDomainSegment(this_object(),
                    x, y, segmentExits, pathCoordinates,
                    DomainProjectionOwner);
                cell["environment"] = domainRoom;
                cell["state exits"] = domainRoom->getExitDirections();
            }
        }
    }

    if (function_exists("getCampaignBreachableEdges", authoredRegion))
    {
        mapping *breachableEdges =
            authoredRegion->getCampaignBreachableEdges();
        if (!pointerp(breachableEdges))
        {
            raise_error(sprintf("Domain region '%s' returned invalid "
                "campaign breach-edge metadata.\n", regionPath));
        }
        foreach (mapping edge in breachableEdges)
        {
            if (!validCampaignBreachableEdge(edge))
            {
                raise_error(sprintf("Domain region '%s' has an invalid "
                    "campaign breach edge.\n", regionPath));
            }
            string edgeId = edge["segment"] + ":" + edge["direction"];
            if (member(campaignBreachableEdges, edgeId))
            {
                raise_error(sprintf("Domain region '%s' has duplicate "
                    "campaign breach edge '%s'.\n", regionPath, edgeId));
            }
            campaignBreachableEdges[edgeId] = edge + ([]);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getDomainExits(int x, int y)
{
    mapping ret = ([]);
    string north = sprintf("%dx%d", x, y + 1);
    string south = sprintf("%dx%d", x, y - 1);
    string east = sprintf("%dx%d", x + 1, y);
    string west = sprintf("%dx%d", x - 1, y);

    if (member(mapIcons, north))
    {
        ret["north"] = north;
    }
    if (member(mapIcons, south))
    {
        ret["south"] = south;
    }
    if (member(mapIcons, east))
    {
        ret["east"] = east;
    }
    if (member(mapIcons, west))
    {
        ret["west"] = west;
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping copyDomainExitDirections(mapping exitDirections)
{
    mapping ret = ([]);
    if (mappingp(exitDirections))
    {
        foreach (string direction, mixed exit in exitDirections)
        {
            if (member(({ "north", "south", "east", "west" }),
                direction) >= 0 && mappingp(exit) &&
                member(exit, "region") && exit["region"] == this_object())
            {
                ret[direction] = exit["destination"];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validStoredCampaignEdge(mapping edge)
{
    mapping offsets = ([
        "north": ({ 0, 1 }),
        "south": ({ 0, -1 }),
        "east": ({ 1, 0 }),
        "west": ({ -1, 0 })
    ]);
    int ret = mappingp(edge) && stringp(edge["segment"]) &&
        stringp(edge["direction"]) && stringp(edge["destination"]) &&
        member(offsets, edge["direction"]);

    if (ret)
    {
        int x = to_int(regreplace(edge["segment"], "x[0-9]+$", "", 1));
        int y = to_int(regreplace(edge["segment"], "^[0-9]+x", "", 1));
        int *offset = offsets[edge["direction"]];
        ret = edge["destination"] == sprintf("%dx%d", x + offset[0],
            y + offset[1]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainSegmentKeysMatch(mapping oldIcons)
{
    int ret = mappingp(oldIcons) && sizeof(oldIcons) == sizeof(mapIcons);

    foreach (string segment in m_indices(mapIcons))
    {
        ret &&= member(oldIcons, segment);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainExitMappingsMatch(mapping first, mapping second)
{
    int ret = mappingp(first) && mappingp(second) &&
        sizeof(first) == sizeof(second);

    foreach (string direction in m_indices(first))
    {
        ret &&= member(second, direction) &&
            first[direction] == second[direction];
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setDomainEdge(string segment, string direction,
    int isOpen);

/////////////////////////////////////////////////////////////////////////////
public nomask mapping *getCampaignBreachableEdges();

/////////////////////////////////////////////////////////////////////////////
public nomask int isCampaignBreachableEdge(mapping edge);

/////////////////////////////////////////////////////////////////////////////
private nomask void applyStoredDomainEdgeChanges(object user,
    string domainName)
{
    mapping campaignDamagedEdges =
        user->getDomainCampaignDamagedEdges(domainName);
    mapping campaignBreachedEdges =
        user->getDomainCampaignBreachedEdges(domainName);

    mapping *breachableEdges = getCampaignBreachableEdges();
    foreach (mapping edge in breachableEdges)
    {
        if (validStoredCampaignEdge(edge))
        {
            object room = this_object()->getEnvironment(edge["segment"]);
            mapping directions = objectp(room) ?
                room->getExitDirections() : 0;
            mapping exits = mappingp(directions) &&
                mappingp(directions["default"]) ?
                directions["default"] : 0;
            mapping currentExit = mappingp(exits) &&
                member(exits, edge["direction"]) ?
                exits[edge["direction"]] : 0;

            if (mappingp(currentExit) &&
                currentExit["region"] == this_object() &&
                currentExit["destination"] == edge["destination"])
            {
                setDomainEdge(edge["segment"], edge["direction"], 0);
            }
        }
    }

    if (mappingp(campaignDamagedEdges))
    {
        foreach (string edgeId, mapping edge in campaignDamagedEdges)
        {
            if (validStoredCampaignEdge(edge) &&
                isDomainSegment(edge["segment"]) &&
                isDomainSegment(edge["destination"]))
            {
                object room =
                    this_object()->getEnvironment(edge["segment"]);
                mapping directions = objectp(room) ?
                    room->getExitDirections() : 0;
                mapping exits = mappingp(directions) &&
                    mappingp(directions["default"]) ?
                    directions["default"] : 0;
                mapping currentExit = mappingp(exits) &&
                    member(exits, edge["direction"]) ?
                    exits[edge["direction"]] : 0;

                if (mappingp(currentExit) &&
                    currentExit["region"] == this_object() &&
                    currentExit["destination"] == edge["destination"])
                {
                    setDomainEdge(edge["segment"], edge["direction"], 0);
                }
            }
        }
    }

    if (mappingp(campaignBreachedEdges))
    {
        foreach (string edgeId, mapping edge in campaignBreachedEdges)
        {
            if (validStoredCampaignEdge(edge) &&
                isCampaignBreachableEdge(edge) &&
                isDomainSegment(edge["segment"]) &&
                isDomainSegment(edge["destination"]))
            {
                setDomainEdge(edge["segment"], edge["direction"], 1);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void refreshDomainProjection(object user, string domainName)
{
    object domainService = getService("domain");
    string domainType = objectp(user) ?
        user->getDomainType(domainName) : 0;
    mapping holding = objectp(domainService) && objectp(user) ?
        domainService->getPlayerHolding(user, domainName) : 0;
    mapping domainInfo = objectp(domainService) && objectp(user) ?
        domainService->getPlayerDomain(user, domainName,
            domainType) : 0;

    if (!objectp(user) || !mappingp(holding) || !mappingp(domainInfo))
    {
        raise_error("Domain region: refreshed projection data is invalid.\n");
    }

    if (!stringp(holding["authored region"]))
    {
        mapping previousIcons = mapIcons + ([]);
        mapping previousEdges = authoredEdges + ([]);
        mapping previousBreachableEdges =
            campaignBreachableEdges + ([]);

        generateIconsForDomain(domainInfo);
        if (!domainSegmentKeysMatch(previousIcons))
        {
            mapIcons = previousIcons;
            authoredEdges = previousEdges;
            campaignBreachableEdges = previousBreachableEdges;
            raise_error("Domain region: component layout changed its "
                "segment coordinates without room projection data.\n");
        }

        string *segments = getDomainSegmentKeys();
        foreach (string segment in segments)
        {
            int x = to_int(regreplace(segment, "x[0-9]+$", "", 1));
            int y = to_int(regreplace(segment, "^[0-9]+x", "", 1));
            mapping cell = member(grid, x) && member(grid[x], y) ?
                grid[x][y] : 0;
            object room = mappingp(cell) ? cell["environment"] : 0;

            if (!objectp(room) ||
                !function_exists("setDomainSegmentExits", room))
            {
                mapIcons = previousIcons;
                authoredEdges = previousEdges;
                campaignBreachableEdges = previousBreachableEdges;
                raise_error(sprintf("Domain region: component layout has "
                    "no projected room for segment '%s'.\n", segment));
            }
        }

        foreach (string segment in segments)
        {
            int x = to_int(regreplace(segment, "x[0-9]+$", "", 1));
            int y = to_int(regreplace(segment, "^[0-9]+x", "", 1));
            mapping cell = grid[x][y];
            object room = cell["environment"];
            mapping exits = getDomainExits(x, y);
            mapping roomDirections = room->getExitDirections();
            mapping currentExits = copyDomainExitDirections(
                mappingp(roomDirections) ?
                    roomDirections["default"] : 0);

            if (!domainExitMappingsMatch(currentExits, exits))
            {
                room->setDomainSegmentExits(exits);
                cell["state exits"] = room->getExitDirections();
            }
        }
    }

    applyStoredDomainEdgeChanges(user, domainName);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setDomainEdge(string segment, string direction, int isOpen)
{
    mapping directionOffsets = ([
        "north": ({ 0, 1 }),
        "south": ({ 0, -1 }),
        "east": ({ 1, 0 }),
        "west": ({ -1, 0 })
    ]);
    mapping reverseDirections = ([
        "north": "south",
        "south": "north",
        "east": "west",
        "west": "east"
    ]);

    if (!isDomainSegment(segment) || !member(directionOffsets, direction))
    {
        raise_error("Domain region: the segment or edge direction is "
            "invalid.\n");
    }

    int x = to_int(regreplace(segment, "x[0-9]+$", "", 1));
    int y = to_int(regreplace(segment, "^[0-9]+x", "", 1));
    int *offset = directionOffsets[direction];
    int neighborX = x + offset[0];
    int neighborY = y + offset[1];
    string neighbor = sprintf("%dx%d", neighborX, neighborY);

    if (!isDomainSegment(neighbor) ||
        (member(authoredEdges, segment) &&
            (!member(authoredEdges[segment], direction) ||
             !member(authoredEdges[neighbor],
                reverseDirections[direction]))))
    {
        raise_error(sprintf("Domain region: '%s' has no authored edge to "
            "the %s.\n", segment, direction));
    }

    object room = mappingp(grid[x][y]) ?
        grid[x][y]["environment"] : 0;
    object neighborRoom = mappingp(grid[neighborX][neighborY]) ?
        grid[neighborX][neighborY]["environment"] : 0;
    if (!objectp(room) || !objectp(neighborRoom))
    {
        raise_error("Domain region: both edge endpoints must be "
            "materialized.\n");
    }

    mapping roomDirections = room->getExitDirections();
    mapping neighborDirections = neighborRoom->getExitDirections();
    mapping roomExits = copyDomainExitDirections(
        roomDirections["default"]);
    mapping neighborExits = copyDomainExitDirections(
        neighborDirections["default"]);

    if (isOpen)
    {
        roomExits[direction] = neighbor;
        neighborExits[reverseDirections[direction]] = segment;
    }
    else
    {
        m_delete(roomExits, direction);
        m_delete(neighborExits, reverseDirections[direction]);
    }

    room->setDomainSegmentExits(roomExits);
    neighborRoom->setDomainSegmentExits(neighborExits);
    grid[x][y]["state exits"] = room->getExitDirections();
    grid[neighborX][neighborY]["state exits"] =
        neighborRoom->getExitDirections();
}

/////////////////////////////////////////////////////////////////////////////
public nomask void addCampaignBreachableEdge(mapping edge)
{
    string *directions = ({ "north", "south", "east", "west" });

    if (!mappingp(edge) || !stringp(edge["segment"]) ||
        !stringp(edge["destination"]) ||
        member(directions, edge["direction"]) < 0)
    {
        raise_error("Domain region: invalid campaign breach-edge metadata.\n");
    }
    else
    {
        string edgeId = edge["segment"] + ":" + edge["direction"];
        if (member(campaignBreachableEdges, edgeId))
        {
            raise_error(sprintf("Domain region: duplicate campaign breach "
                "edge '%s'.\n", edgeId));
        }
        else
        {
            campaignBreachableEdges[edgeId] = edge + ([]);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping *getCampaignBreachableEdges()
{
    mapping *ret = ({});
    string *edgeIds = sort_array(m_indices(campaignBreachableEdges),
        (: $1 < $2 :));

    foreach (string edgeId in edgeIds)
    {
        ret += ({ campaignBreachableEdges[edgeId] + ([]) });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isCampaignBreachableEdge(mapping edge)
{
    int ret = 0;
    if (validCampaignBreachableEdge(edge))
    {
        string edgeId = edge["segment"] + ":" + edge["direction"];
        ret = member(campaignBreachableEdges, edgeId) &&
            campaignBreachableEdges[edgeId]["destination"] ==
                edge["destination"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void loadDomain(object user, string domainName)
{
    object domainService = getService("domain");

    DomainLocation = domainName;
    if (objectp(user) && function_exists("RealName", user))
    {
        DomainProjectionOwner = user->RealName();
    }

    mapping holding = domainService->getPlayerHolding(user, domainName);
    mapping domainInfo = domainService->getPlayerDomain(
        user, domainName, user->getDomainType(domainName));

    if (mappingp(holding) && stringp(holding["authored region"]))
    {
        loadAuthoredDomain(holding["authored region"]);
    }
    else
    {
        generateIconsForDomain(domainInfo);

        MaxX = 0;
        MaxY = 0;
        rooms = ({});
        foreach (string location in m_indices(mapIcons))
        {
            int x = to_int(regreplace(location, "x[0-9]+$", "", 1));
            int y = to_int(regreplace(location, "^[0-9]+x", "", 1));
            if (x + 1 > MaxX)
            {
                MaxX = x + 1;
            }
            if (y + 1 > MaxY)
            {
                MaxY = y + 1;
            }
        }

        grid = ([]);
        for (int i = 0; i < MaxX; i++)
        {
            grid[i] = ([]);
            for (int j = 0; j < MaxY; j++)
            {
                string location = sprintf("%dx%d", i, j);
                grid[i][j] = ([
                    "x": i,
                    "y": j,
                    "room type": "none",
                    "is placed": 0,
                    "exits": ([]),
                    "environment": 0
                ]);

                if (member(mapIcons, location))
                {
                    grid[i][j]["room type"] = location;
                    grid[i][j]["is placed"] = 1;
                    grid[i][j]["environment"] =
                        clone_object("/lib/environment/environment.c");
                    grid[i][j]["environment"]->configureDomainSegment(
                        this_object(), i, j, location,
                        getDomainExits(i, j));
                    grid[i][j]["state exits"] =
                        grid[i][j]["environment"]->getExitDirections();
                }
            }
        }

    }
    applyStoredDomainEdgeChanges(user, domainName);
}

/////////////////////////////////////////////////////////////////////////////
public nomask string **getDomainMapIcon(string location)
{
    return (member(mapIcons, location)) ? mapIcons[location] : 
        ({ ({ " ", " ", " " }),
           ({ " ", " ", " " }),
           ({ " ", " ", " " }) });
}
