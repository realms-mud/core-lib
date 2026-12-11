//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHiringMenu(object user, string location)
{
    mapping ret = ([]);
    object service = getService("domain");
    string *holdings = objectp(user) &&
        function_exists("getPlayerHoldingLocations", user) ?
        user->getPlayerHoldingLocations() : ({});

    if (stringp(location) && member(holdings, location) > -1)
    {
        string *professions = ({
            "arcane craftsman", "architect", "blacksmith", "carpenter",
            "engineer", "foreman", "forester", "miner", "stonemason"
        });
        string *ratings = ({ "apprentice", "journeyman" });

        foreach (string profession in professions)
        {
            foreach (string rating in ratings)
            {
                int cost =
                    service->getDomainHenchmanHireCost(profession, rating);
                string title = service->generateTitle(rating + " " +
                    profession);

                ret[to_string(sizeof(ret) + 1)] = ([
                    "name": sprintf("Hire %s ($%d)", title, cost),
                    "type": "hire",
                    "profession": profession,
                    "rating": rating,
                    "cost": cost,
                    "description": sprintf(
                        "Recruit a %s for %d gold. This is a one-time "
                        "recruitment fee; there are no recurring wages or "
                        "automatic age-based dismissal.\n",
                        title, cost),
                    "canShow": cost > 0
                ]);
            }
        }
    }

    return ret;
}
