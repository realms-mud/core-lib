//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/environment/modules/environment/elements.c";
virtual inherit "/lib/environment/modules/environment/exits.c";
virtual inherit "/lib/environment/modules/environment/region.c";

private int DomainSegmentConfigured = 0;
private string DomainReturnExit;
private string DomainProjectionOwner;

/////////////////////////////////////////////////////////////////////////////
public nomask int isDomainEnvironment()
{
    return DomainSegmentConfigured;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string domainProjectionOwner()
{
    return DomainProjectionOwner;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void clearDomainStationProjections()
{
    foreach (object item in all_inventory(this_object()))
    {
        if (objectp(item) && function_exists("query", item) &&
            item->query("domain station projection"))
        {
            destruct(item);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void refreshDomainStationProjections(object viewer)
{
    object region = getRegion();
    object owner = 0;
    object domainService = getService("domain");

    clearDomainStationProjections();
    if (DomainSegmentConfigured && objectp(region) &&
        function_exists("domainLocation", region) &&
        function_exists("domainProjectionOwner", region) &&
        objectp(viewer) && function_exists("RealName", viewer) &&
        stringp(viewer->RealName()) &&
        objectp(domainService))
    {
        string ownerName = region->domainProjectionOwner();
        if (stringp(ownerName) &&
            lower_case(ownerName) == lower_case(viewer->RealName()))
        {
            owner = viewer;
        }
        else if (stringp(ownerName))
        {
            owner = domainService->findOnlineDomainCampaignOwner(ownerName);
        }

        if (objectp(owner))
        {
            mapping *projections =
                domainService->getDomainStationProjectionsForPlayer(owner,
                    region->domainLocation(), getCoordinates());
            foreach (mapping projection in projections)
            {
                object item = clone_object("/lib/items/item.c");
                item->set("domain station projection",
                    projection["reference"]);
                item->set("name", projection["name"]);
                item->set("short", projection["short"]);
                item->set("long", projection["long"]);
                item->set("ungettable", 1);
                item->set("no steal", 1);
                item->set("no sell", 1);
                if (projection["interaction"] ==
                    "domain storehouse clerk")
                {
                    item->set("domain station projection interaction",
                        projection["interaction"]);
                    item->set("domain station projection location",
                        region->domainLocation());
                    item->set("domain storehouse clerk roster id",
                        projection["roster id"]);
                    item->set("aliases", ({ "clerk" }));
                }
                move_object(item, this_object());
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public nomask void setDomainSegmentExits(mapping segmentExits)
{
    mapping directionOffsets = ([
        "north": ({ 0, 1 }),
        "south": ({ 0, -1 }),
        "east": ({ 1, 0 }),
        "west": ({ -1, 0 })
    ]);
    object region = getRegion();

    if (!DomainSegmentConfigured || !mappingp(segmentExits) ||
        !objectp(region))
    {
        raise_error("Domain environment: exits can only be updated for a "
            "configured segment.\n");
    }

    foreach (string direction, string destination in segmentExits)
    {
        if (!member(directionOffsets, direction) ||
            !stringp(destination) || !region->isDomainSegment(destination))
        {
            raise_error(sprintf("Domain environment: '%s' is not a valid "
                "segment exit.\n", direction));
        }

        int *offset = directionOffsets[direction];
        int destinationX = to_int(regreplace(destination, "x[0-9]+$", "",
            1));
        int destinationY = to_int(regreplace(destination, "^[0-9]+x", "",
            1));
        if ((destinationX != xCoordinate() + offset[0]) ||
            (destinationY != yCoordinate() + offset[1]))
        {
            raise_error(sprintf("Domain environment: '%s' must lead to the "
                "adjacent segment in that direction.\n", destination));
        }
    }

    mapping externalExits = ([]);
    if (member(exits, "default") && mappingp(exits["default"]))
    {
        foreach (string direction, mixed exit in exits["default"])
        {
            if (!mappingp(exit) || exit["region"] != region)
            {
                externalExits[direction] = exit;
            }
        }
    }
    exits["default"] = externalExits;
    foreach (string direction, string destination in segmentExits)
    {
        addRegionExit(direction, destination, region);
    }

    if (stringp(DomainReturnExit) && sizeof(DomainReturnExit))
    {
        addExit("out", DomainReturnExit);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void configureAuthoredDomainSegment(object region, int x, int y,
    mapping segmentExits, mapping pathCoordinates, string owner)
{
    if (!objectp(region) || !mappingp(segmentExits) ||
        !mappingp(pathCoordinates))
    {
        raise_error("Domain environment: authored segment data is "
            "invalid.\n");
    }

    DomainSegmentConfigured = 1;
    DomainProjectionOwner = owner;
    setCoordinates(region, x, y);
    m_delete(environmentalElements, "cloned");

    exits = ([]);
    foreach (string state, mapping stateExits in segmentExits)
    {
        exits[state] = stateExits + ([]);
        foreach (string direction, mixed destination in exits[state])
        {
            if (stringp(destination) && member(pathCoordinates, destination))
            {
                string destinationPath = destination;
                string destinationCoordinate = pathCoordinates[destination];
                exits[state][direction] = ([
                    "destination": destinationCoordinate,
                    "region": region
                ]);

                if (member(environmentalElements["doors"], state) &&
                    member(environmentalElements["doors"][state],
                        destinationPath))
                {
                    environmentalElements["doors"][state]
                        [destinationCoordinate] =
                        environmentalElements["doors"][state]
                            [destinationPath];
                    m_delete(environmentalElements["doors"][state],
                        destinationPath);
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setDomainReturnExit(string destination)
{
    if (!DomainSegmentConfigured || !stringp(destination) ||
        !sizeof(destination))
    {
        raise_error("Domain environment: the return destination is "
            "invalid.\n");
    }

    DomainReturnExit = destination;
    addExit("out", destination);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void configureDomainSegment(object region, int x, int y,
    string decorator, mapping exits)
{
    setInterior("/lib/environment/interiors/courtyard.c");
    setCoordinates(region, x, y);
    DomainSegmentConfigured = 1;
    if (!member(environmentalElements, "decorator"))
    {
        environmentalElements["decorator"] = ([]);
    }
    environmentalElements["decorator"]["default"] = decorator;
    setDomainSegmentExits(exits);
}
