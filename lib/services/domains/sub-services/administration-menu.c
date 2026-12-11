//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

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
        string description = sprintf(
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
                description += sprintf(
                    "%s: %d seconds until completion; "
                    "%d worker roles assigned.\n",
                    projectName, secondsRemaining, workerCount);
            }
        }

        ret["1"] = ([
            "name": "Review Domain Project Status",
            "type": "status",
            "description": description,
            "canShow": 1
        ]);
    }

    return ret;
}
