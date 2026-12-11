//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

private mapping harvestData = ([]);

/////////////////////////////////////////////////////////////////////////////
protected nomask void addHarvestInformation(object environmentalElement)
{
    string *resources = environmentalElement->harvestableResources();
    if (sizeof(resources))
    {
        foreach(string resource in resources)
        {
            if (!member(harvestData, resource))
            {
                harvestData[resource] = ({});
            }
            harvestData[resource] += ({ environmentalElement });
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask object harvestResource(string resource, object user)
{
    object ret = 0;

    if (member(harvestData, resource) && sizeof(harvestData[resource]))
    {
        foreach(object element in harvestData[resource])
        {
            if (objectp(element) && element->elementIsAvailable(user))
            {
                ret = element->harvestResource(resource, user,
                    this_object());
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getCapturableHarvestSite(string resource)
{
    mapping ret = 0;
    object region = call_other(this_object(), "getRegion");

    if (member(harvestData, resource) && objectp(region) &&
        function_exists("authoredRegionIdentity", region) &&
        function_exists("getCoordinates", this_object()))
    {
        string regionIdentity = region->authoredRegionIdentity();
        string coordinates = call_other(this_object(), "getCoordinates");

        if (stringp(regionIdentity) &&
            strstr(regionIdentity, "/areas/") == 0 &&
            stringp(coordinates) && sizeof(coordinates))
        {
            foreach (object element in harvestData[resource])
            {
                if (objectp(element) &&
                    function_exists("getCrewProductionConfiguration",
                        element))
                {
                    mapping configuration =
                        element->getCrewProductionConfiguration(resource);
                    if (mappingp(configuration) && sizeof(configuration))
                    {
                        string siteIdentity = sprintf("%s|%s|%s|%s",
                            regionIdentity, coordinates,
                            configuration["site key"],
                            configuration["resource id"]);
                        ret = configuration + ([
                            "site identity": siteIdentity,
                            "region identity": regionIdentity,
                            "coordinates": coordinates,
                            "resource name": resource
                        ]);
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs string harvestStatistics(object user, string item)
{
    string ret = 0;

    if (sizeof(harvestData))
    {
        ret = "";

        string *items = (item && member(harvestData, item)) ?
            ({ item }) : sort_array(m_indices(harvestData), (: $1 > $2 :));

        foreach(string resource in items)
        {
            foreach(object element in harvestData[resource])
            {
                if (objectp(element) && 
                    element->elementIsAvailable(user) &&
                    (member(element->harvestableResources(1), resource) > -1))
                {
                    ret += element->getHarvestStatistics(
                        user, this_object(), resource) + "\n";

                    mapping site = getCapturableHarvestSite(resource);
                    object service = getService("domain");
                    if (mappingp(site) && objectp(service) &&
                        service->isResourceSiteClaimed(user,
                            site["site identity"]))
                    {
                        ret += "This site is tagged for crew production.\n";
                    }
                }
            }
        }
    }

    if (!ret)
    {
        ret = "There is nothing in this environment that can be harvested.\n";
    }
    return ret;
}
