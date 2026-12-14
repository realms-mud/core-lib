//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string projectStatusDescription(string location,
    mapping pending, mapping completed)
{
    string ret = sprintf(
        "Holding: %s\nCompleted sections: %d\n"
        "Projects in progress: %d\n",
        location, sizeof(completed), sizeof(pending));

    foreach (string projectId in getIndices(pending))
    {
        mapping project = pending[projectId];
        if (mappingp(project))
        {
            string projectName = stringp(project["name"]) ?
                project["name"] : projectId;
            int secondsRemaining =
                intp(project["construction completion"]) ?
                project["construction completion"] - time() : 0;
            if (secondsRemaining < 0)
            {
                secondsRemaining = 0;
            }

            int workerCount = mappingp(project["assigned workers"]) ?
                sizeof(project["assigned workers"]) : 0;
            ret += sprintf("%s: %d seconds until completion; "
                "%d worker roles assigned.\n", projectName,
                secondsRemaining, workerCount);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getAdministrationMenu(object user, string location)
{
    mapping ret = ([]);
    string *holdings = objectp(user) &&
        function_exists("getPlayerHoldingLocations", user) ?
        user->getPlayerHoldingLocations() : ({});

    if (stringp(location) && member(holdings, location) > -1 &&
        function_exists("getPendingDomainProjects", user) &&
        function_exists("getDomainUpgrades", user))
    {
        mapping pending = user->getPendingDomainProjects(location);
        mapping completed = user->getDomainUpgrades(location);
        ret["1"] = ([
            "name": "Review Domain Project Status",
            "type": "status",
            "description": projectStatusDescription(location, pending,
                completed),
            "canShow": 1
        ]);

        foreach (string element in getIndices(pending))
        {
            mapping project = pending[element];
            if (mappingp(project) &&
                intp(project["construction completion"]) &&
                project["construction completion"] > time())
            {
                string key = to_string(sizeof(ret) + 1);
                string projectName = stringp(project["name"]) ?
                    project["name"] : element;
                ret[key] = ([
                    "name": sprintf("Cancel %s", generateTitle(projectName)),
                    "type": "cancel project",
                    "element": element,
                    "description": sprintf("Cancel the pending %s project. "
                        "Consumed materials are not refunded; assigned "
                        "workers are released.\n", projectName),
                    "canShow": 1
                ]);
            }
        }
    }

    return ret;
}
