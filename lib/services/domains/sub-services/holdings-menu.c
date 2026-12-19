//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHoldingsMenu(object user, string location)
{
    mapping ret = ([]);
    mapping taskMenu = objectp(user) ?
        this_object()->getTaskMenu(user, location) : ([]);
    int nextChoice = 1;

    if (mappingp(taskMenu))
    {
        string *keys = sort_array(m_indices(taskMenu),
            (: to_int($1) > to_int($2) :));

        foreach (string key in keys)
        {
            mapping option = taskMenu[key];
            if (mappingp(option) &&
                member(({ "facility stock", "resource site stock",
                    "domain storehouse" }), option["type"]) >= 0)
            {
                ret[to_string(nextChoice++)] = option + ([]);
            }
        }
    }

    if (!sizeof(ret))
    {
        ret["1"] = ([
            "name": "No Managed Resource Stock",
            "type": "status",
            "description": "There is no active resource work order or "
                "storehouse stock to manage for this holding. To enroll an "
                "authored resource site, stand at the site and use "
                "'harvest tag <resource> for <owned holding>'.\n",
            "canShow": 1
        ]);
    }

    return ret;
}
