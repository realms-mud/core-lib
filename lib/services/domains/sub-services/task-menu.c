//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
#define LEGACY_RESOURCE_SITE_CYCLE_SECONDS (60 * 60)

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
private nomask string resourceSiteToolRequirementDescription(
    mapping workOrder)
{
    string ret = "the required harvesting tool";
    mixed requirement = workOrder["required equipment"];
    object limitor = getService("limitor");

    if (mappingp(requirement) && objectp(limitor))
    {
        ret = limitor->describeEquipmentRequirement(requirement);
    }
    else if (pointerp(requirement) && sizeof(requirement))
    {
        if (mappingp(requirement[0]) && objectp(limitor))
        {
            string *descriptions = ({});
            foreach (mapping subRequirement in requirement)
            {
                descriptions += ({
                    limitor->describeEquipmentRequirement(subRequirement)
                });
            }
            ret = implode(descriptions, " and ");
        }
        else
        {
            ret = implode(requirement, " or ");
        }
    }
    else if (stringp(requirement))
    {
        ret = requirement;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int workOrderHasExpiredHireling(object user,
    mapping workOrder)
{
    int ret = 0;
    mapping assignedWorkers = mappingp(workOrder["assigned workers"]) ?
        workOrder["assigned workers"] : ([]);
    string workerRole = stringp(workOrder["worker role"]) ?
        workOrder["worker role"] : "miner";
    string *roles = ({ workerRole, "foreman" });

    foreach (string role in roles)
    {
        string rosterId = stringp(role) ?
            assignedWorkers[role] : 0;
        object worker = stringp(rosterId) ?
            user->getHenchmanById(rosterId) : 0;
        ret ||= objectp(worker) && worker->isHirelingExpired();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string workOrderProductionStatus(object user, string location,
    string siteIdentity, mapping workOrder, int cycleSeconds,
    int outputPerCycle)
{
    string ret = "Production schedule is unavailable.";
    object dueWorkService = getService("dueWork");
    int staffed = 0;
    if (objectp(dueWorkService) && mappingp(workOrder) &&
        intp(cycleSeconds) && cycleSeconds > 0 &&
        intp(outputPerCycle) && outputPerCycle > 0 &&
        mappingp(workOrder["assigned workers"]) &&
        intp(workOrder["source remaining"]) &&
        intp(workOrder["stock"]) && intp(workOrder["capacity"]) &&
        intp(workOrder["last processed"]))
    {
        mapping workers = user->getDomainHenchmenForService();
        if (stringp(siteIdentity) && sizeof(siteIdentity))
        {
            staffed = dueWorkService->domainResourceSiteWorkOrderIsStaffed(
                location, siteIdentity, workOrder, workers, user);
        }
        else
        {
            staffed = dueWorkService->domainFacilityWorkOrderIsStaffed(
                location, workOrder, workers, user);
        }

        if (workOrder["paused"] == 1)
        {
            ret = "Paused by owner; production clock stopped.";
        }
        else if (workOrder["source remaining"] <= 0)
        {
            ret = "Waiting: the source reserve is depleted.";
        }
        else if (workOrder["stock"] >= workOrder["capacity"])
        {
            ret = "Waiting: output stock is full; transfer stock to resume.";
        }
        else if (stringp(siteIdentity) &&
            workOrder["tool requirement configured"] != 1)
        {
            ret = "Waiting: the resource-site tool requirement is unknown; "
                "re-tag the site to refresh its work order.";
        }
        else if (workOrderHasExpiredHireling(user, workOrder))
        {
            ret = "Waiting: assigned staff have an expired retainer; "
                "replace the worker.";
        }
        else if (stringp(siteIdentity) &&
            member(workOrder, "required equipment") &&
            stringp(workOrder["assigned workers"]
                [workOrder["worker role"]]) &&
            objectp(user->getHenchmanById(workOrder["assigned workers"]
                [workOrder["worker role"]])) &&
            !dueWorkService->domainResourceSiteWorkerHasRequiredEquipment(
                workOrder, user->getHenchmanById(workOrder["assigned workers"]
                    [workOrder["worker role"]])))
        {
            ret = sprintf("Waiting: equip the assigned worker with %s; "
                "choose the resource-site tool provision option.",
                resourceSiteToolRequirementDescription(workOrder));
        }
        else if (!staffed)
        {
            string role = stringp(siteIdentity) && sizeof(siteIdentity) ?
                workOrder["worker role"] : "miner";
            if (!stringp(role) || !sizeof(role))
            {
                role = "worker";
            }
            string workerId = workOrder["assigned workers"][role];
            string foremanId = workOrder["assigned workers"]["foreman"];
            ret = !stringp(workerId) ?
                sprintf("Waiting: assign a %s.", role) :
                (!stringp(foremanId) ?
                    "Waiting: assign a foreman." :
                    "Waiting: assigned staff are unavailable.");
        }
        else if (workOrder["capacity"] - workOrder["stock"] <
            outputPerCycle)
        {
            ret = "Waiting: remaining capacity is below one output cycle.";
        }
        else if (member(workOrder, "seasons"))
        {
            object environmentService = getService("environment");
            int secondsPerWorldMinute = 0;
            if (!pointerp(workOrder["seasons"]) ||
                !sizeof(workOrder["seasons"]))
            {
                raise_error("Seasonal resource site work order has an "
                    "invalid season schedule.\n");
            }
            if (!objectp(environmentService) ||
                !function_exists("worldMinute", environmentService) ||
                !function_exists("worldMinuteIntervalSeconds",
                    environmentService) ||
                !function_exists("seasonalMinutesBetween",
                    environmentService))
            {
                raise_error("Could not check seasonal resource site "
                    "production status.\n");
            }

            secondsPerWorldMinute =
                environmentService->worldMinuteIntervalSeconds();
            if (secondsPerWorldMinute <= 0)
            {
                raise_error("The environment service returned an invalid "
                    "world minute interval.\n");
            }

            if (intp(workOrder["last processed world minute"]) &&
                intp(workOrder["seasonal cycle progress"]))
            {
                int currentWorldMinute = environmentService->worldMinute();
                int lastWorldMinute =
                    workOrder["last processed world minute"];
                int elapsedEligibleSeconds =
                    workOrder["seasonal cycle progress"];

                if (currentWorldMinute >= lastWorldMinute)
                {
                    int elapsedSeasonalMinutes =
                        environmentService->seasonalMinutesBetween(
                            lastWorldMinute, currentWorldMinute,
                            workOrder["seasons"]);
                    elapsedEligibleSeconds +=
                        elapsedSeasonalMinutes *
                        secondsPerWorldMinute;
                }

                int remainingEligibleMinutes =
                    (cycleSeconds - elapsedEligibleSeconds +
                        secondsPerWorldMinute - 1) /
                    secondsPerWorldMinute;
                ret = elapsedEligibleSeconds >= cycleSeconds ?
                    "Production catch-up is pending." :
                    sprintf("Waiting: next production cycle after %d "
                        "eligible world-minute(s).",
                        remainingEligibleMinutes);
            }
            else
            {
                ret = "Waiting: seasonal production clock is initializing.";
            }
        }
        else
        {
            int elapsed = time() - workOrder["last processed"];
            int remaining = cycleSeconds - elapsed % cycleSeconds;
            ret = elapsed >= cycleSeconds ?
                "Production catch-up is pending." :
                sprintf("Waiting: next production cycle in %d minute(s).",
                    (remaining + 59) / 60);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void addMiningCompanyWorkOrderOptions(object user, string location,
    mapping workOrder, mapping state)
{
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
        string productionStatus = workOrderProductionStatus(user, location,
            0, workOrder, workOrder["cycle seconds"],
            workOrder["output per cycle"]);

        state["menu"]["2"] = ([
            "name": "Review Mining Company Work Order",
            "type": "status",
            "description": sprintf("Mining company work order at %s:\n"
                "  Stock: %d of %d %s\n"
                "  Ore reserve cycles remaining: %d of %d\n"
                "  Assigned miner: %s\n"
                "  Assigned foreman: %s\n"
                "  Production: %s\n",
                location, workOrder["stock"], workOrder["capacity"],
                workOrder["product"], workOrder["source remaining"],
                workOrder["source total"], minerName, foremanName,
                productionStatus),
            "canShow": 1
        ]);
        state["menu"][to_string(state["next choice"])] = ([
            "name": "Manage Mining Company Stock and Port Link",
            "type": "facility stock",
            "description": "View the mine stock ledger, configure an "
                "authorized port warehouse, or transfer stock there.\n",
            "canShow": 1
        ]);
        state["next choice"] = state["next choice"] + 1;
        if (workOrder["paused"] == 1)
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": "Resume Mining Company Production",
                "type": "resume mining company production",
                "description": "Resume mining-company production. Its "
                    "production clock restarts now; no paused time is "
                    "backfilled.\n",
                "canShow": 1
            ]);
        }
        else
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": "Pause Mining Company Production",
                "type": "pause mining company production",
                "description": "Pause mining-company production. No output "
                    "will accrue until you resume it.\n",
                "canShow": 1
            ]);
        }
        state["next choice"] = state["next choice"] + 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addResourceSiteWorkOrderOptions(object user, string location,
    mapping resourceOrders, mapping state)
{
    foreach (string siteIdentity, mapping siteOrder in resourceOrders)
    {
        string role = siteOrder["worker role"];
        string workerId = siteOrder["assigned workers"][role];
        string foremanId = siteOrder["assigned workers"]["foreman"];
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
        int cycleSeconds = member(siteOrder, "cycle seconds") &&
            intp(siteOrder["cycle seconds"]) ?
            siteOrder["cycle seconds"] :
            LEGACY_RESOURCE_SITE_CYCLE_SECONDS;
        int outputPerCycle = member(siteOrder, "output per cycle") &&
            intp(siteOrder["output per cycle"]) ?
            siteOrder["output per cycle"] :
            siteOrder["quantity per hour"];
        string productionStatus = workOrderProductionStatus(user, location,
            siteIdentity, siteOrder, cycleSeconds, outputPerCycle);

        state["menu"][to_string(state["next choice"])] = ([
            "name": sprintf("Review Resource Site: %s",
                siteOrder["resource name"]),
            "type": "status",
            "description": sprintf("Resource site %s at %s:\n"
                "  Stock: %d of %d %s\n"
                "  Reserve remaining: %d of %d\n"
                "  Assigned %s: %s\n"
                "  Assigned foreman: %s\n"
                "  Production: %s\n",
                siteOrder["resource name"], location,
                siteOrder["stock"], siteOrder["capacity"],
                siteOrder["product"], siteOrder["source remaining"],
                siteOrder["source total"], role, workerName, foremanName,
                productionStatus),
            "canShow": 1
        ]);
        state["next choice"] = state["next choice"] + 1;
        if (siteOrder["paused"] == 1)
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": sprintf("Resume %s Site Production",
                    siteOrder["resource name"]),
                "type": "resume resource site production",
                "site identity": siteIdentity,
                "description": sprintf("Resume production at the %s "
                    "resource site. Its clock restarts now; seasonal "
                    "progress already earned is retained.\n",
                    siteOrder["resource name"]),
                "canShow": 1
            ]);
        }
        else
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": sprintf("Pause %s Site Production",
                    siteOrder["resource name"]),
                "type": "pause resource site production",
                "site identity": siteIdentity,
                "description": sprintf("Pause production at the %s "
                    "resource site. No production will accrue until you "
                    "resume it.\n", siteOrder["resource name"]),
                "canShow": 1
            ]);
        }
        state["next choice"] = state["next choice"] + 1;
        if (siteOrder["tool requirement configured"] == 1 &&
            member(siteOrder, "required equipment") &&
            stringp(workerId) && objectp(assignedWorker) &&
            !getService("dueWork")->
                domainResourceSiteWorkerHasRequiredEquipment(siteOrder,
                    assignedWorker))
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": sprintf("Provision %s with matching tools",
                    workerName),
                "type": "provision resource site tool",
                "site identity": siteIdentity,
                "roster id": workerId,
                "description": sprintf("Move the required matching equipment "
                    "from your inventory to %s for this resource site. It "
                    "will be returned when the assignment ends.\n",
                    workerName),
                "canShow": 1
            ]);
            state["next choice"] = state["next choice"] + 1;
        }
        state["menu"][to_string(state["next choice"])] = ([
            "name": sprintf("Manage %s Site Stock and Port Link",
                siteOrder["resource name"]),
            "type": "resource site stock",
            "site identity": siteIdentity,
            "description": "View site stock, link an existing port "
                "warehouse, or transfer this commodity.\n",
            "canShow": 1
        ]);
        state["next choice"] = state["next choice"] + 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private void appendWorkerStatus(object worker, mapping duty,
    int projectBound, mapping state)
{
    state["description"] += sprintf("  %s (%s): %s",
        this_object()->getHenchmanDisplayName(worker), worker->type(),
        worker->activity());
    if (mappingp(duty))
    {
        state["description"] += sprintf(" - %s: %s",
            duty["duty"], duty["reference"]);
    }

    if (projectBound)
    {
        state["description"] += " [project-bound; managed by project]";
    }
    else if (mappingp(duty))
    {
        state["description"] += " [assigned; release available]";
    }
    else if (worker->activity() != "idle")
    {
        state["description"] += " [busy; unavailable for new duties]";
    }
    else
    {
        state["description"] += " [available for assignment]";
    }
    state["description"] += "\n";
}

/////////////////////////////////////////////////////////////////////////////
private void addResourceSiteReleaseOptions(object worker, string rosterId,
    mapping resourceOrders, mapping state)
{
    foreach (string siteIdentity, mapping siteOrder in resourceOrders)
    {
        string workerRole = siteOrder["worker role"];
        if (siteOrder["assigned workers"][workerRole] == rosterId ||
            siteOrder["assigned workers"]["foreman"] == rosterId)
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": sprintf("Release %s from %s site",
                    this_object()->getHenchmanDisplayName(worker),
                    siteOrder["resource name"]),
                "type": "release resource site",
                "site identity": siteIdentity,
                "roster id": rosterId,
                "duty": "harvest site",
                "reference": "resource site:" + siteIdentity,
                "description": sprintf("Release %s from "
                    "the %s resource site.\n",
                    this_object()->getHenchmanDisplayName(worker),
                    siteOrder["resource name"]),
                "canShow": 1
            ]);
            state["next choice"] = state["next choice"] + 1;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addDutyReleaseOption(object worker, string rosterId,
    mapping duty, mapping state)
{
    state["menu"][to_string(state["next choice"])] = ([
        "name": sprintf("Release %s from %s",
            this_object()->getHenchmanDisplayName(worker), duty["duty"]),
        "type": "release duty",
        "roster id": rosterId,
        "duty": duty["duty"],
        "reference": duty["reference"],
        "description": sprintf("Release %s from %s.\n",
            this_object()->getHenchmanDisplayName(worker), duty["duty"]),
        "canShow": 1
    ]);
    state["next choice"] = state["next choice"] + 1;
}

/////////////////////////////////////////////////////////////////////////////
private void addStorehouseClerkReleaseOption(object worker,
    string rosterId, string location, mapping state)
{
    state["menu"][to_string(state["next choice"])] = ([
        "name": sprintf("Release %s from storehouse clerk duty",
            this_object()->getHenchmanDisplayName(worker)),
        "type": "release storehouse clerk",
        "roster id": rosterId,
        "duty": "domain storehouse clerk",
        "reference": location,
        "description": sprintf("Release %s from storehouse clerk duty.\n",
            this_object()->getHenchmanDisplayName(worker)),
        "canShow": 1
    ]);
    state["next choice"] = state["next choice"] + 1;
}

/////////////////////////////////////////////////////////////////////////////
private void addStorehouseClerkAssignmentOption(object user,
    object worker, string rosterId, string location, mapping state)
{
    mapping storehouse =
        this_object()->getDomainStorehouse(user, location);
    object currentClerk =
        this_object()->getDomainStorehouseClerkForPlayer(user, location);

    if (storehouse["active"] && !objectp(currentClerk) &&
        worker->activity() == "idle" && !worker->isHirelingExpired())
    {
        state["menu"][to_string(state["next choice"])] = ([
            "name": sprintf("Assign %s as the storehouse clerk",
                this_object()->getHenchmanDisplayName(worker)),
            "type": "assign storehouse clerk",
            "roster id": rosterId,
            "duty": "domain storehouse clerk",
            "reference": location,
            "description": sprintf("Assign %s to serve as the clerk at "
                "the completed domain storehouse.\n",
                this_object()->getHenchmanDisplayName(worker)),
            "canShow": 1
        ]);
        state["next choice"] = state["next choice"] + 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addFixedEmplacementCrewReleaseOption(object worker,
    string rosterId, mapping duty, mapping state)
{
    state["menu"][to_string(state["next choice"])] = ([
        "name": sprintf("Release %s from fixed emplacement crew",
            this_object()->getHenchmanDisplayName(worker)),
        "type": "release fixed emplacement crew",
        "roster id": rosterId,
        "duty": duty["duty"],
        "reference": duty["reference"],
        "description": sprintf("Release %s from fixed emplacement crew.\n",
            this_object()->getHenchmanDisplayName(worker)),
        "canShow": 1
    ]);
    state["next choice"] = state["next choice"] + 1;
}

/////////////////////////////////////////////////////////////////////////////
private void addFacilityWorkAssignmentOption(object worker, string rosterId,
    string location, mapping workOrder, mapping state)
{
    if (sizeof(workOrder) &&
        member(({ "miner", "foreman" }), worker->type()) >= 0 &&
        !stringp(workOrder["assigned workers"][worker->type()]) &&
        workOrder["source remaining"] > 0 &&
        workOrder["stock"] < workOrder["capacity"])
    {
        state["menu"][to_string(state["next choice"])] = ([
            "name": sprintf("Assign %s to the mining "
                "company work order",
                this_object()->getHenchmanDisplayName(worker)),
            "type": "assign facility work",
            "roster id": rosterId,
            "duty": "facility work order",
            "reference": sprintf("domain facility:%s:"
                "mining company", location),
            "description": sprintf("Assign %s as the "
                "%s for the mining company work order.\n",
                this_object()->getHenchmanDisplayName(worker),
                worker->type()),
            "canShow": 1
        ]);
        state["next choice"] = state["next choice"] + 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addResourceSiteWorkAssignmentOptions(object worker,
    string rosterId, mapping resourceOrders, mapping state)
{
    foreach (string siteIdentity, mapping siteOrder in resourceOrders)
    {
        string role = siteOrder["worker role"];
        string slot = worker->type() == role ? role :
            (worker->type() == "foreman" ? "foreman" : 0);
        if (stringp(slot) &&
            !stringp(siteOrder["assigned workers"][slot]) &&
            siteOrder["source remaining"] > 0 &&
            siteOrder["stock"] < siteOrder["capacity"])
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": sprintf("Assign %s to the %s "
                    "resource site",
                    this_object()->getHenchmanDisplayName(worker),
                    siteOrder["resource name"]),
                "type": "assign resource site",
                "site identity": siteIdentity,
                "roster id": rosterId,
                "duty": "harvest site",
                "reference": "resource site:" + siteIdentity,
                "description": sprintf("Assign %s to the "
                    "%s resource site.\n",
                    this_object()->getHenchmanDisplayName(worker),
                    siteOrder["resource name"]),
                "canShow": 1
            ]);
            state["next choice"] = state["next choice"] + 1;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addGeneralDutyAssignmentOption(object worker, string rosterId,
    string location, mapping state)
{
    state["menu"][to_string(state["next choice"])] = ([
        "name": sprintf("Assign %s to general duties",
            this_object()->getHenchmanDisplayName(worker)),
        "type": "assign duty",
        "roster id": rosterId,
        "duty": "general duties",
        "reference": location,
        "description": sprintf("Assign %s to general "
            "duties at %s.\n",
            this_object()->getHenchmanDisplayName(worker), location),
        "canShow": 1
    ]);
    state["next choice"] = state["next choice"] + 1;
}

/////////////////////////////////////////////////////////////////////////////
private void addWorkerTaskOptions(object worker, string rosterId,
    string location, object user, mapping duty, int projectBound,
    mapping workOrder, mapping resourceOrders, mapping state)
{
    if (!projectBound && mappingp(duty) && duty["duty"] == "harvest site")
    {
        addResourceSiteReleaseOptions(worker, rosterId, resourceOrders,
            state);
    }
    else if (!projectBound && mappingp(duty) &&
        duty["duty"] == "fixed emplacement crew")
    {
        addFixedEmplacementCrewReleaseOption(worker, rosterId, duty, state);
    }
    else if (!projectBound && mappingp(duty) &&
        duty["duty"] == "domain storehouse clerk" &&
        duty["reference"] == location)
    {
        addStorehouseClerkReleaseOption(worker, rosterId, location, state);
    }
    else if (!projectBound && mappingp(duty))
    {
        addDutyReleaseOption(worker, rosterId, duty, state);
    }
    else if (!projectBound && !mappingp(duty) &&
        worker->activity() == "idle")
    {
        addFacilityWorkAssignmentOption(worker, rosterId, location,
            workOrder, state);
        addResourceSiteWorkAssignmentOptions(worker, rosterId,
            resourceOrders, state);
        addStorehouseClerkAssignmentOption(user, worker, rosterId, location,
            state);
        addGeneralDutyAssignmentOption(worker, rosterId, location, state);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addFixedEmplacementCrewOptions(mapping workers,
    mapping projects, mapping providers, mapping state)
{
    foreach (string providerKey, mapping provider in providers)
    {
        mapping blueprint = provider["blueprint"];
        mapping crew = mappingp(blueprint) &&
            mappingp(blueprint["crew"]) ? blueprint["crew"] : ([]);
        mapping assignments = mappingp(provider["assigned workers"]) ?
            provider["assigned workers"] : ([]);

        foreach (string role, int required in crew)
        {
            mixed assignedIds = assignments[role];
            int assignedCount = pointerp(assignedIds) ?
                sizeof(assignedIds) : 0;
            if (assignedCount < required && provider["condition"] > 0)
            {
                foreach (string rosterId, object worker in workers)
                {
                    mapping duty = objectp(worker) ?
                        worker->dutyAssignment() : 0;
                    int projectBound = taskWorkerIsProjectBound(projects,
                        rosterId) || (mappingp(duty) &&
                        duty["duty"] == "pending project");

                    if (objectp(worker) && worker->type() == role &&
                        worker->activity() == "idle" &&
                        !mappingp(duty) && !projectBound)
                    {
                        state["menu"][to_string(state["next choice"])] = ([
                            "name": sprintf(
                                "Assign %s to %s crew",
                                this_object()->getHenchmanDisplayName(worker),
                                blueprint["name"]),
                            "type": "assign fixed emplacement crew",
                            "roster id": rosterId,
                            "provider section":
                                provider["provider"]["section"],
                            "blueprint": provider["provider"]["blueprint"],
                            "duty": "fixed emplacement crew",
                            "reference": provider["duty reference"],
                            "description": sprintf(
                                "Assign %s as an %s for the %s.\n",
                                this_object()->getHenchmanDisplayName(worker),
                                role, blueprint["name"]),
                            "canShow": 1
                        ]);
                        state["next choice"] = state["next choice"] + 1;
                    }
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private string fixedEmplacementRepairMaterialList(mapping materials)
{
    string *parts = ({});
    if (mappingp(materials))
    {
        foreach (string materialName in
            sort_array(m_indices(materials), (: $1 > $2 :)))
        {
            parts += ({ sprintf("%d %s", materials[materialName],
                materialName) });
        }
    }
    return implode(parts, ", ");
}

/////////////////////////////////////////////////////////////////////////////
private void addFixedEmplacementRepairOptions(object user, string location,
    mapping providers, mapping state)
{
    object domainService = getService("domain");
    if (objectp(domainService) && mappingp(providers))
    {
        foreach (string providerKey, mapping provider in providers)
        {
            if (provider["condition"] < 100)
            {
                mapping materials =
                    domainService->getFixedEmplacementRepairMaterialsForPlayer(
                        user, location, providerKey);
                if (mappingp(materials) && sizeof(materials))
                {
                    string emplacement = provider["blueprint"]["name"];
                    state["menu"][to_string(state["next choice"])] = ([
                        "name": sprintf("Repair %s (%d%% condition)",
                            emplacement, provider["condition"]),
                        "type": "repair fixed emplacement",
                        "provider key": providerKey,
                        "description": sprintf("Repair the %s at %s from "
                            "%d%% to full condition. Materials required: "
                            "%s.\n", emplacement, provider["segment"],
                            provider["condition"],
                            fixedEmplacementRepairMaterialList(materials)),
                        "canShow": 1
                    ]);
                    state["next choice"] = state["next choice"] + 1;
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addDomainEdgeRepairOptions(object user, string location,
    mapping state)
{
    object domainService = getService("domain");
    mapping edges = objectp(domainService) ?
        domainService->getRepairableDomainEdgesForPlayer(user, location) :
        ([]);

    foreach (string edgeId in sort_array(m_indices(edges),
        (: $1 < $2 :)))
    {
        mapping edge = edges[edgeId];
        string repairType = edge["repair type"];
        string name = repairType == "breached gate" ?
            "Restore breached gate" : "Repair damaged passage";
        string description = repairType == "breached gate" ?
            sprintf("Restore the gate at %s %s to its authored closed state. "
                "This passage repair does not rebuild the gate structure.\n",
                edge["segment"], edge["direction"]) :
            sprintf("Restore the damaged passage from %s to %s. This "
                "passage repair does not rebuild its surrounding structure.\n",
                edge["segment"], edge["destination"]);

        state["menu"][to_string(state["next choice"])] = ([
            "name": sprintf("%s (%s %s)", name, edge["segment"],
                edge["direction"]),
            "type": "repair domain edge",
            "edge id": edgeId,
            "description": description,
            "canShow": 1
        ]);
        state["next choice"] = state["next choice"] + 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addStaffRosterOptions(object user, string location,
    mapping workers, mapping projects, mapping workOrder,
    mapping resourceOrders, mapping state)
{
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

                appendWorkerStatus(worker, duty, projectBound, state);
                addWorkerTaskOptions(worker, rosterId, location, user, duty,
                    projectBound, workOrder, resourceOrders, state);
            }
        }
    }
    else
    {
        state["description"] += "  No staff are assigned to this holding.\n";
    }
}

/////////////////////////////////////////////////////////////////////////////
private string structuralRepairMaterialList(mapping materials)
{
    string *parts = ({});
    if (mappingp(materials))
    {
        foreach (string materialName in
            sort_array(m_indices(materials), (: $1 > $2 :)))
        {
            parts += ({ sprintf("%d %s", materials[materialName],
                materialName) });
        }
    }
    return implode(parts, ", ");
}

/////////////////////////////////////////////////////////////////////////////
private void addDomainStructureRepairOptions(object user, string location,
    mapping state)
{
    object domainService = getService("domain");
    mapping structures = objectp(domainService) ?
        domainService->getCommittedDomainStructuresForPlayer(user, location) :
        ([]);

    if (objectp(domainService) && mappingp(structures))
    {
        foreach (string section, mapping structure in structures)
        {
            if (structure["condition"] < 100)
            {
                mapping materials =
                    domainService->getDomainStructureRepairMaterialsForPlayer(
                        user, location, section);
                if (mappingp(materials) && sizeof(materials))
                {
                    state["menu"][to_string(state["next choice"])] = ([
                        "name": sprintf("Repair %s (%d%% condition)",
                            generateTitle(structure["name"]),
                            structure["condition"]),
                        "type": "repair domain structure",
                        "component section": section,
                        "description": sprintf("Repair the %s at %s from "
                            "%d%% to full condition. Materials required: "
                            "%s.\n", generateTitle(structure["name"]),
                            implode(structure["segments"], ", "),
                            structure["condition"],
                            structuralRepairMaterialList(materials)),
                        "canShow": 1
                    ]);
                    state["next choice"] = state["next choice"] + 1;
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTaskMenu(object user, string location)
{
    mapping state = ([
        "menu": ([]),
        "next choice": 2,
        "description": ""
    ]);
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
        object domainService = getService("domain");
        mapping fixedEmplacements = objectp(domainService) ?
            domainService->getCommittedFixedEmplacementProvidersForPlayer(
                user, location) : ([]);
        state["description"] = sprintf("Staff at %s:\n", location);

        if (sizeof(workOrder))
        {
            state["next choice"] = 3;
        }
        addMiningCompanyWorkOrderOptions(user, location, workOrder, state);
        addResourceSiteWorkOrderOptions(user, location, resourceOrders,
            state);
        mapping domainStorehouse =
            this_object()->getDomainStorehouse(user, location);
        if (domainStorehouse["active"])
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": domainStorehouse["floorplan"] == "lumber yard" ?
                    "Manage Lumber Yard" : "Manage Domain Storehouse",
                "type": "domain storehouse",
                "description": domainStorehouse["floorplan"] == "lumber yard" ?
                    "Deposit or withdraw registered wood materials from "
                    "this completed lumber yard.\n" :
                    "Deposit or withdraw eligible materials from this "
                    "completed holding storehouse, link an existing leased "
                    "port warehouse, or transfer ledger stock there. This "
                    "does not dispatch cargo.\n",
                "canShow": 1
            ]);
            state["next choice"] = state["next choice"] + 1;
        }
        else if (this_object()->hasRetainedDomainStorehouse(user,
            location))
        {
            state["menu"][to_string(state["next choice"])] = ([
                "name": "Recover Retained Storehouse Materials",
                "type": "domain storehouse",
                "description": "Withdraw materials retained after changing "
                    "the storage floorplan. Deposits are unavailable.\n",
                "canShow": 1
            ]);
            state["next choice"] = state["next choice"] + 1;
        }
        state["menu"][to_string(state["next choice"])] = ([
            "name": "Manage Holding Fleet",
            "type": "holding fleet",
            "description": "Purchase and manage vehicles based at this "
                "holding, and assign local staff as crew. Connected ports "
                "allow vessels with matching routes.\n",
            "canShow": 1
        ]);
        state["next choice"] = state["next choice"] + 1;
        addStaffRosterOptions(user, location, workers, projects, workOrder,
            resourceOrders, state);
        addFixedEmplacementCrewOptions(workers, projects, fixedEmplacements,
            state);
        addFixedEmplacementRepairOptions(user, location, fixedEmplacements,
            state);
        addDomainStructureRepairOptions(user, location, state);
        addDomainEdgeRepairOptions(user, location, state);
        state["menu"]["1"] = ([
            "name": "Review Staff Duties",
            "type": "status",
            "description": state["description"],
            "canShow": 1
        ]);
    }

    return state["menu"];
}
