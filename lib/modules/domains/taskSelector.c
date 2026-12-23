//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private object SubselectorObj;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Main Menu";
    Type = "Task Management";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object Service = getService("domain");
    if (Service)
    {
        Data = Service->getTaskMenu(User, Location);
    }
    else
    {
        Data = ([]);
    }
    Data[to_string(sizeof(Data) + 1)] = ([
        "name": "Exit Task Management Menu",
        "type": "exit",
        "description": "This option lets you exit the task management menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isDutyActionAvailable(string type, string rosterId,
    string duty, string reference)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == type &&
                option["roster id"] == rosterId &&
                option["duty"] == duty &&
                option["reference"] == reference)
            {
                ret = 1;
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isStorehouseClerkActionAvailable(string type,
    string rosterId)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == type &&
                option["roster id"] == rosterId)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isResourceSiteToolProvisionAvailable(
    string siteIdentity, string rosterId)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == "provision resource site tool" &&
                option["site identity"] == siteIdentity &&
                option["roster id"] == rosterId)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isTaskActionAvailable(string type)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == type)
            {
                ret = 1;
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isResourceSiteProductionActionAvailable(string type,
    string siteIdentity)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == type &&
                option["site identity"] == siteIdentity)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isMiningCompanyProductionActionAvailable(string type)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == type)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isFixedEmplacementRepairAvailable(string providerKey)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == "repair fixed emplacement" &&
                option["provider key"] == providerKey)
            {
                ret = 1;
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isDomainEdgeRepairAvailable(string edgeId)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == "repair domain edge" &&
                option["edge id"] == edgeId)
            {
                ret = 1;
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isDomainStructureRepairAvailable(string section)
{
    int ret = 0;
    object Service = getService("domain");

    if (Service)
    {
        mapping currentMenu = Service->getTaskMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == "repair domain structure" &&
                option["component section"] == section)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    object domainService = getService("domain");

    if (User && member(Data, selection))
    {
        if (Data[selection]["type"] == "exit")
        {
            ret = 1;
        }
        else if (Data[selection]["type"] == "status")
        {
            tell_object(User, Data[selection]["description"]);
            ret = 0;
        }
        else if (Data[selection]["type"] == "facility stock")
        {
            if (isTaskActionAvailable("facility stock"))
            {
                SubselectorObj = clone_object(
                    "/lib/modules/domains/facilityStockSelector.c");
                SubselectorObj->setLocation(Location);
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
            else
            {
                tell_object(User, "This holding has no active mining "
                    "company work order.\n");
            }
            ret = 0;
        }
        else if (Data[selection]["type"] == "resource site stock")
        {
            if (isTaskActionAvailable("resource site stock"))
            {
                SubselectorObj = clone_object(
                    "/lib/modules/domains/facilityStockSelector.c");
                SubselectorObj->setLocation(Location);
                SubselectorObj->setResourceSiteIdentity(
                    Data[selection]["site identity"]);
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
            else
            {
                tell_object(User, "That resource site is no longer "
                    "available at this holding.\n");
            }
            ret = 0;
        }
        else if (Data[selection]["type"] == "domain storehouse")
        {
            if (isTaskActionAvailable("domain storehouse"))
            {
                SubselectorObj = clone_object(
                    "/lib/modules/domains/domainStorehouseSelector.c");
                SubselectorObj->setLocation(Location);
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
            else
            {
                tell_object(User, "This holding has no completed warehouse "
                    "floorplan.\n");
            }
            ret = 0;
        }
        else if (Data[selection]["type"] == "holding fleet")
        {
            if (isTaskActionAvailable("holding fleet"))
            {
                SubselectorObj = clone_object(
                    "/lib/modules/domains/trading/selectors/"
                    "vehicleSelector.c");
                SubselectorObj->setLocation(Location);
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
            else
            {
                tell_object(User,
                    "This is not one of your active holdings.\n");
            }
            ret = 0;
        }
        else if (Data[selection]["type"] == "assign storehouse clerk")
        {
            int assigned = isStorehouseClerkActionAvailable(
                Data[selection]["type"], Data[selection]["roster id"]) &&
                domainService->assignDomainStorehouseClerkForPlayer(User,
                    Location, Data[selection]["roster id"]);
            if (assigned)
            {
                tell_object(User,
                    "Staff member assigned as the storehouse clerk.\n");
                catch(User->notifyCustomEvent("onDomainDutyAssigned");
                    nolog);
            }
            else
            {
                tell_object(User, "Could not assign that staff member as "
                    "the storehouse clerk. Check that the storehouse is "
                    "complete and the worker is idle at this holding.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "release storehouse clerk")
        {
            int released =
                isStorehouseClerkActionAvailable(Data[selection]["type"],
                    Data[selection]["roster id"]) &&
                domainService->releaseDomainStorehouseClerkForPlayer(User,
                    Location, Data[selection]["roster id"]);
            if (released)
            {
                tell_object(User, "Storehouse clerk duty released.\n");
                catch(User->notifyCustomEvent("onDomainDutyReleased");
                    nolog);
            }
            else
            {
                tell_object(User,
                    "Could not release the storehouse clerk duty.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "assign duty")
        {
            if (isDutyActionAvailable(Data[selection]["type"],
                Data[selection]["roster id"], Data[selection]["duty"],
                Data[selection]["reference"]) &&
                domainService->assignHenchmanToDutyForPlayer(User,
                Data[selection]["roster id"],
                Data[selection]["duty"], Data[selection]["reference"]))
            {
                tell_object(User, "Staff member assigned to general duties.\n");
                catch(User->notifyCustomEvent("onDomainDutyAssigned");
                    nolog);
            }
            else
            {
                tell_object(User, "Could not assign that staff member. They "
                    "may be busy, already assigned, or reserved for a pending "
                    "project. No duty was changed.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "assign facility work")
        {
            if (isDutyActionAvailable(Data[selection]["type"],
                Data[selection]["roster id"], Data[selection]["duty"],
                Data[selection]["reference"]) &&
                domainService->assignHenchmanToFacilityWorkOrderForPlayer(
                    User, Location,
                    Data[selection]["roster id"]))
            {
                tell_object(User, "Staff member assigned to the mining "
                    "company work order.\n");
                mapping workOrder =
                    User->getDomainFacilityWorkOrder(Location);
                mapping assignedWorkers =
                    mappingp(workOrder["assigned workers"]) ?
                    workOrder["assigned workers"] : ([]);
                if (stringp(assignedWorkers["miner"]) &&
                    sizeof(assignedWorkers["miner"]) &&
                    stringp(assignedWorkers["foreman"]) &&
                    sizeof(assignedWorkers["foreman"]))
                {
                    catch(User->notifyCustomEvent(
                        "onMiningWorkOrderStarted"); nolog);
                }
            }
            else
            {
                tell_object(User, "Could not assign that staff member to "
                    "the facility work order. Check that the worker is an "
                    "idle miner or foreman and the work order has an open "
                    "staff position.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "assign resource site")
        {
            if (isDutyActionAvailable(Data[selection]["type"],
                Data[selection]["roster id"], Data[selection]["duty"],
                Data[selection]["reference"]) &&
                domainService->assignHenchmanToResourceSiteForPlayer(
                    User, Location,
                    Data[selection]["site identity"],
                    Data[selection]["roster id"]))
            {
                tell_object(User, "Staff member assigned to the resource "
                    "site.\n");
                mapping workOrder = User->getDomainResourceSiteWorkOrder(
                    Location, Data[selection]["site identity"]);
                mapping assignedWorkers =
                    mappingp(workOrder["assigned workers"]) ?
                    workOrder["assigned workers"] : ([]);
                if (stringp(assignedWorkers[workOrder["worker role"]]) &&
                    sizeof(assignedWorkers[workOrder["worker role"]]) &&
                    stringp(assignedWorkers["foreman"]) &&
                    sizeof(assignedWorkers["foreman"]))
                {
                    catch(User->notifyCustomEvent(
                        "onResourceSiteWorkStarted"); nolog);
                }
            }
            else
            {
                tell_object(User, "Could not assign that worker. The site "
                    "may be full, the worker may be busy, or their role may "
                    "not match this site.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] ==
            "provision resource site tool")
        {
            if (isResourceSiteToolProvisionAvailable(
                Data[selection]["site identity"],
                Data[selection]["roster id"]) &&
                domainService->provisionHenchmanForResourceSiteForPlayer(
                    User, Location, Data[selection]["site identity"],
                    Data[selection]["roster id"]))
            {
                tell_object(User, "The required equipment was equipped on "
                    "the assigned worker and will be returned when the duty "
                    "ends.\n");
            }
            else
            {
                tell_object(User, "The required tools could not be "
                    "provisioned. Matching equipment must be in your "
                    "inventory and "
                    "usable by the assigned worker.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "release resource site")
        {
            int released =
                isDutyActionAvailable(Data[selection]["type"],
                    Data[selection]["roster id"], Data[selection]["duty"],
                    Data[selection]["reference"]) &&
                domainService->releaseHenchmanFromResourceSiteForPlayer(
                    User, Location,
                    Data[selection]["site identity"],
                    Data[selection]["roster id"]);
            if (released)
            {
                tell_object(User, "Staff duty released.\n");
            }
            else
            {
                tell_object(User, "Could not release that site duty.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] ==
            "pause resource site production" ||
            Data[selection]["type"] ==
            "resume resource site production")
        {
            int paused = Data[selection]["type"] ==
                "pause resource site production";
            string action = paused ? "Pause" : "Resume";
            int changed = isResourceSiteProductionActionAvailable(
                Data[selection]["type"], Data[selection]["site identity"]) &&
                domainService->setResourceSiteProductionPausedForPlayer(
                    User, Location, Data[selection]["site identity"], paused);
            if (changed)
            {
                tell_object(User, sprintf("Resource-site production %s.\n",
                    paused ? "paused" : "resumed"));
            }
            else
            {
                tell_object(User, sprintf("Could not %s resource-site "
                    "production. No change was saved.\n",
                    lower_case(action)));
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] ==
            "pause mining company production" ||
            Data[selection]["type"] ==
            "resume mining company production")
        {
            int paused = Data[selection]["type"] ==
                "pause mining company production";
            string action = paused ? "Pause" : "Resume";
            int changed = isMiningCompanyProductionActionAvailable(
                Data[selection]["type"]) &&
                domainService->setMiningCompanyProductionPausedForPlayer(
                    User, Location, paused);
            if (changed)
            {
                tell_object(User, sprintf("Mining-company production %s.\n",
                    paused ? "paused" : "resumed"));
            }
            else
            {
                tell_object(User, sprintf("Could not %s mining-company "
                    "production. No change was saved.\n",
                    lower_case(action)));
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] ==
            "assign fixed emplacement crew")
        {
            if (isDutyActionAvailable(Data[selection]["type"],
                Data[selection]["roster id"], Data[selection]["duty"],
                Data[selection]["reference"]) &&
                domainService->assignHenchmanToFixedEmplacementForPlayer(
                    User, Location, Data[selection]["provider section"],
                    Data[selection]["blueprint"],
                    Data[selection]["roster id"]))
            {
                tell_object(User,
                    "Staff member assigned to the fixed emplacement.\n");
                catch(User->notifyCustomEvent("onDomainDutyAssigned");
                    nolog);
            }
            else
            {
                tell_object(User, "Could not assign that staff member to "
                    "the fixed emplacement. Check that the emplacement is "
                    "completed and the worker is an idle local crew member.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] ==
            "release fixed emplacement crew")
        {
            int released =
                isDutyActionAvailable(Data[selection]["type"],
                    Data[selection]["roster id"], Data[selection]["duty"],
                    Data[selection]["reference"]) &&
                domainService->releaseHenchmanFromFixedEmplacementForPlayer(
                    User, Location, Data[selection]["roster id"],
                    Data[selection]["reference"]);
            if (released)
            {
                tell_object(User, "Staff duty released.\n");
                catch(User->notifyCustomEvent("onDomainDutyReleased");
                    nolog);
            }
            else
            {
                tell_object(User,
                    "Could not release that fixed emplacement duty.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "repair fixed emplacement")
        {
            int repaired = isFixedEmplacementRepairAvailable(
                Data[selection]["provider key"]) ?
                domainService->repairFixedEmplacementForPlayer(User, Location,
                    Data[selection]["provider key"]) : 0;
            if (repaired == 1)
            {
                tell_object(User,
                    "The fixed emplacement has been repaired.\n");
            }
            else if (repaired == 2)
            {
                tell_object(User, "The repair save outcome is uncertain. "
                    "Reconnect before attempting the repair again.\n");
            }
            else
            {
                tell_object(User, "Could not repair that fixed emplacement. "
                    "Check that the required materials are available.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "repair domain edge")
        {
            int repaired = isDomainEdgeRepairAvailable(
                Data[selection]["edge id"]) ?
                domainService->repairCampaignDomainEdgeForPlayer(User,
                    Location, Data[selection]["edge id"]) : 0;
            if (repaired)
            {
                if (repaired == 1)
                {
                    tell_object(User,
                        "The domain passage has been repaired.\n");
                }
                else
                {
                    tell_object(User, "The repair save outcome is uncertain. "
                        "Reconnect before attempting the repair again.\n");
                }
            }
            else
            {
                tell_object(User, "Could not repair that domain passage. "
                    "Its campaign state may have changed; no repair was "
                    "applied.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "repair domain structure")
        {
            int repaired = isDomainStructureRepairAvailable(
                Data[selection]["component section"]) ?
                domainService->repairDomainStructureForPlayer(User, Location,
                    Data[selection]["component section"]) : 0;
            if (repaired == 1)
            {
                tell_object(User,
                    "The domain structure has been repaired.\n");
            }
            else if (repaired == 2)
            {
                tell_object(User, "The repair save outcome is uncertain. "
                    "Reconnect before attempting the repair again.\n");
            }
            else
            {
                tell_object(User, "Could not repair that domain structure. "
                    "Check that the required materials are available.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
        else if (Data[selection]["type"] == "release duty")
        {
            int released = 0;
            if (Data[selection]["duty"] == "facility work order")
            {
                released = isDutyActionAvailable(
                    Data[selection]["type"],
                    Data[selection]["roster id"], Data[selection]["duty"],
                    Data[selection]["reference"]) &&
                    domainService->releaseHenchmanFromFacilityWorkOrderForPlayer(
                        User,
                        Location,
                        Data[selection]["roster id"]);
            }
            else if (isDutyActionAvailable(Data[selection]["type"],
                Data[selection]["roster id"], Data[selection]["duty"],
                Data[selection]["reference"]))
            {
                released = domainService->releaseHenchmanDutyForPlayer(User,
                    Data[selection]["roster id"], Data[selection]["duty"],
                    Data[selection]["reference"]);
            }

            if (released)
            {
                tell_object(User, "Staff duty released.\n");
                catch(User->notifyCustomEvent("onDomainDutyReleased");
                    nolog);
            }
            else
            {
                tell_object(User, "Could not release that duty. The "
                    "assignment may have changed or be managed by a pending "
                    "project. No duty was changed.\n");
            }
            setUpUserForSelection();
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    if (User)
    {
        setUpUserForSelection();
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    return objectp(SubselectorObj);
}
