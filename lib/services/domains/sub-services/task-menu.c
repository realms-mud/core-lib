//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int taskWorkerIsProjectBound(mapping projects,
    string rosterId)
{
    int ret = 0;

    if (mappingp(projects))
    {
        foreach (string element, mapping project in projects)
        {
            if (mappingp(project["assigned workers"]))
            {
                foreach (string workerType, mapping workers
                    in project["assigned workers"])
                {
                    if (mappingp(workers) && member(workers, rosterId) &&
                        mappingp(workers[rosterId]) &&
                        !member(workers[rosterId], "legacy unresolved"))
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
public nomask mapping getTaskMenu(object user, string location)
{
    mapping ret = ([]);
    string *holdings = objectp(user) &&
        function_exists("getPlayerHoldingLocations", user) ?
        user->getPlayerHoldingLocations() : ({});

    if (stringp(location) && member(holdings, location) > -1)
    {
        object dueWorkService = getService("dueWork");
        if (objectp(dueWorkService))
        {
            dueWorkService->reconcileDomainProductionForPlayer(user, 1);
        }
        mapping workers = user->getHenchmenAtLocation(location);
        mapping projects = user->getPendingDomainProjects(location);
        mapping workOrder = user->getDomainFacilityWorkOrder(location);
        mapping resourceOrders =
            user->getDomainResourceSiteWorkOrders(location);
        string description = sprintf("Staff at %s:\n", location);
        int nextChoice = sizeof(workOrder) ? 3 : 2;

        if (sizeof(workOrder))
        {
            object assignedMiner = stringp(
                workOrder["assigned workers"]["miner"]) ?
                user->getHenchmanById(
                    workOrder["assigned workers"]["miner"]) : 0;
            object assignedForeman = stringp(
                workOrder["assigned workers"]["foreman"]) ?
                user->getHenchmanById(
                    workOrder["assigned workers"]["foreman"]) : 0;
            string minerName = objectp(assignedMiner) ?
                this_object()->getHenchmanDisplayName(assignedMiner) :
                "unassigned";
            string foremanName = objectp(assignedForeman) ?
                this_object()->getHenchmanDisplayName(assignedForeman) :
                "unassigned";

            ret["2"] = ([
                "name": "Review Mining Company Work Order",
                "type": "status",
                "description": sprintf("Mining company work order at %s:\n"
                    "  Stock: %d of %d %s\n"
                    "  Ore reserve cycles remaining: %d of %d\n"
                    "  Assigned miner: %s\n"
                    "  Assigned foreman: %s\n",
                    location, workOrder["stock"], workOrder["capacity"],
                    workOrder["product"],
                    workOrder["source remaining"],
                    workOrder["source total"], minerName, foremanName),
                "canShow": 1
            ]);
            ret[to_string(nextChoice++)] = ([
                "name": "Manage Mining Company Stock and Port Link",
                "type": "facility stock",
                "description": "View the mine stock ledger, configure an "
                    "authorized port warehouse, or transfer stock there.\n",
                "canShow": 1
            ]);
        }

        foreach (string siteIdentity, mapping siteOrder in resourceOrders)
        {
            string role = siteOrder["worker role"];
            string workerId =
                siteOrder["assigned workers"][role];
            string foremanId =
                siteOrder["assigned workers"]["foreman"];
            object assignedWorker = stringp(workerId) ?
                user->getHenchmanById(workerId) : 0;
            object assignedForeman = stringp(foremanId) ?
                user->getHenchmanById(foremanId) : 0;
            string workerName = objectp(assignedWorker) ?
                this_object()->getHenchmanDisplayName(assignedWorker) :
                "unassigned";
            string foremanName = objectp(assignedForeman) ?
                this_object()->getHenchmanDisplayName(assignedForeman) :
                "unassigned";
            ret[to_string(nextChoice++)] = ([
                "name": sprintf("Review Resource Site: %s",
                    siteOrder["resource name"]),
                "type": "status",
                "description": sprintf("Resource site %s at %s:\n"
                    "  Stock: %d of %d %s\n"
                    "  Reserve remaining: %d of %d\n"
                    "  Assigned %s: %s\n"
                    "  Assigned foreman: %s\n",
                    siteOrder["resource name"], location,
                    siteOrder["stock"], siteOrder["capacity"],
                    siteOrder["product"], siteOrder["source remaining"],
                    siteOrder["source total"], role, workerName,
                    foremanName),
                "canShow": 1
            ]);
            ret[to_string(nextChoice++)] = ([
                "name": sprintf("Manage %s Site Stock and Port Link",
                    siteOrder["resource name"]),
                "type": "resource site stock",
                "site identity": siteIdentity,
                "description": "View site stock, link an existing port "
                    "warehouse, or transfer this commodity.\n",
                "canShow": 1
            ]);
        }

        if (mappingp(workers) && sizeof(workers))
        {
            foreach (string rosterId in getIndices(workers))
            {
                object worker = workers[rosterId];
                if (objectp(worker))
                {
                    mapping duty = worker->dutyAssignment();
                    int projectBound = taskWorkerIsProjectBound(projects,
                        rosterId) || (mappingp(duty) &&
                        duty["duty"] == "pending project");

                    description += sprintf("  %s (%s): %s",
                        this_object()->getHenchmanDisplayName(worker),
                        worker->type(), worker->activity());
                    if (mappingp(duty))
                    {
                        description += sprintf(" - %s: %s",
                            duty["duty"], duty["reference"]);
                    }

                    if (projectBound)
                    {
                        description += " [project-bound; managed by project]";
                    }
                    else if (mappingp(duty))
                    {
                        description += " [assigned; release available]";
                    }
                    else if (worker->activity() != "idle")
                    {
                        description += " [busy; unavailable for new duties]";
                    }
                    else
                    {
                        description += " [available for assignment]";
                    }
                    description += "\n";

                    if (!projectBound && mappingp(duty) &&
                        duty["duty"] == "harvest site")
                    {
                        foreach (string siteIdentity, mapping siteOrder
                            in resourceOrders)
                        {
                            string workerRole = siteOrder["worker role"];
                            if (siteOrder["assigned workers"][workerRole] ==
                                rosterId ||
                                siteOrder["assigned workers"]["foreman"] ==
                                rosterId)
                            {
                                ret[to_string(nextChoice)] = ([
                                    "name": sprintf("Release %s from %s site",
                                        this_object()->getHenchmanDisplayName(
                                            worker),
                                        siteOrder["resource name"]),
                                    "type": "release resource site",
                                    "site identity": siteIdentity,
                                    "roster id": rosterId,
                                    "duty": "harvest site",
                                    "reference": "resource site:" +
                                        siteIdentity,
                                    "description": sprintf("Release %s from "
                                        "the %s resource site.\n",
                                        this_object()->getHenchmanDisplayName(
                                            worker),
                                        siteOrder["resource name"]),
                                    "canShow": 1
                                ]);
                                nextChoice++;
                            }
                        }
                    }
                    else if (!projectBound && mappingp(duty))
                    {
                        ret[to_string(nextChoice)] = ([
                            "name": sprintf("Release %s from %s",
                                this_object()->getHenchmanDisplayName(worker),
                                duty["duty"]),
                            "type": "release duty",
                            "roster id": rosterId,
                            "duty": duty["duty"],
                            "reference": duty["reference"],
                            "description": sprintf("Release %s from %s.\n",
                                this_object()->getHenchmanDisplayName(worker),
                                duty["duty"]),
                            "canShow": 1
                        ]);
                        nextChoice++;
                    }
                    else if (!projectBound && !mappingp(duty) &&
                        worker->activity() == "idle")
                    {
                        if (sizeof(workOrder) &&
                            member(({ "miner", "foreman" }),
                                worker->type()) >= 0 &&
                            !stringp(workOrder["assigned workers"]
                                [worker->type()]) &&
                            workOrder["source remaining"] > 0 &&
                            workOrder["stock"] < workOrder["capacity"])
                        {
                            ret[to_string(nextChoice)] = ([
                                "name": sprintf("Assign %s to the mining "
                                    "company work order",
                                    this_object()->getHenchmanDisplayName(
                                        worker)),
                                "type": "assign facility work",
                                "roster id": rosterId,
                                "duty": "facility work order",
                                "reference": sprintf("domain facility:%s:"
                                    "mining company", location),
                                "description": sprintf("Assign %s as the "
                                    "%s for the mining company work order.\n",
                                    this_object()->getHenchmanDisplayName(
                                        worker),
                                    worker->type()),
                                "canShow": 1
                            ]);
                            nextChoice++;
                        }

                        foreach (string siteIdentity, mapping siteOrder
                            in resourceOrders)
                        {
                            string role = siteOrder["worker role"];
                            string slot = worker->type() == role ? role :
                                (worker->type() == "foreman" ?
                                    "foreman" : 0);
                            if (stringp(slot) &&
                                !stringp(siteOrder["assigned workers"][slot]) &&
                                siteOrder["source remaining"] > 0 &&
                                siteOrder["stock"] < siteOrder["capacity"])
                            {
                                ret[to_string(nextChoice)] = ([
                                    "name": sprintf("Assign %s to the %s "
                                        "resource site",
                                        this_object()->getHenchmanDisplayName(
                                            worker),
                                        siteOrder["resource name"]),
                                    "type": "assign resource site",
                                    "site identity": siteIdentity,
                                    "roster id": rosterId,
                                    "duty": "harvest site",
                                    "reference": "resource site:" +
                                        siteIdentity,
                                    "description": sprintf("Assign %s to the "
                                        "%s resource site.\n",
                                        this_object()->getHenchmanDisplayName(
                                            worker),
                                        siteOrder["resource name"]),
                                    "canShow": 1
                                ]);
                                nextChoice++;
                            }
                        }

                        ret[to_string(nextChoice)] = ([
                            "name": sprintf("Assign %s to general duties",
                                this_object()->getHenchmanDisplayName(worker)),
                            "type": "assign duty",
                            "roster id": rosterId,
                            "duty": "general duties",
                            "reference": location,
                            "description": sprintf("Assign %s to general "
                                "duties at %s.\n",
                                this_object()->getHenchmanDisplayName(worker),
                                location),
                            "canShow": 1
                        ]);
                        nextChoice++;
                    }
                }
            }
        }
        else
        {
            description += "  No staff are assigned to this holding.\n";
        }

        ret["1"] = ([
            "name": "Review Staff Duties",
            "type": "status",
            "description": description,
            "canShow": 1
        ]);
    }

    return ret;
}
