//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private object SubselectorObj;
private int justDisplayedStatus = 0;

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
    Type = "Vehicle Management";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int nextMenuOption(mapping menu)
{
    int ret = 1;
    while (member(menu, to_string(ret)))
    {
        ret++;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasLocalVehicleCargo()
{
    int ret = 0;
    object *vehicles = objectp(User) ?
        User->getVehiclesAtLocation(Location) : ({});
    if (pointerp(vehicles))
    {
        foreach (object vehicle in vehicles)
        {
            if (objectp(vehicle) && sizeof(vehicle->getCargo()))
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object Service = getService("vehicleManagement");
    if (Service)
    {
        Data = Service->getVehicleMenu(User, Location);
    }
    if (hasLocalVehicleCargo())
    {
        mapping pendingJourney =
            getService("travel")->getPendingJourney(User);
        int journeyPending = mappingp(pendingJourney) &&
            sizeof(pendingJourney);
        Data[to_string(nextMenuOption(Data))] = ([
            "name": "Discard Cargo",
            "type": "discard cargo",
            "description": journeyPending ?
                "Cargo cannot be discarded while a journey is pending.\n" :
                "Permanently discard cargo from a local vehicle.\n",
            "canShow": !journeyPending
        ]);
    }
    Data[to_string(nextMenuOption(Data))] = ([
        "name": "Exit Vehicle Management Menu",
        "type": "exit",
        "description": "This option lets you exit the vehicle management menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        ret = (Data[selection]["type"] == "exit") || (selection == "abort");

        if (!ret && Data[selection]["canShow"])
        {
            string type = Data[selection]["type"];
            ret = 0;

            switch(type)
            {
                case "purchase":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/vehiclePurchaseSelector.c");
                    SubselectorObj->setLocation(Location);
                    break;
                }
                case "hull fabrication":
                case "hull projects":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/"
                        "hullConstructionSelector.c");
                    SubselectorObj->setLocation(Location);
                    SubselectorObj->setYard(Data[selection]["yard"]);
                    break;
                }
                case "view":
                {
                    object *vehicles = User->getVehiclesAtLocation(Location);
                    foreach(object vehicle in vehicles)
                    {
                        if (objectp(vehicle))
                        {
                            tell_object(User, vehicle->getVehicleStatus(User));
                        }
                    }
                    justDisplayedStatus = 1;
                    ret = -1;
                    break;
                }
                case "manage":
                {
                    object vehicle = Data[selection]["vehicle"];
                    if (objectp(vehicle))
                    {
                        SubselectorObj = clone_object(
                            "/lib/modules/domains/trading/selectors/vehicleEnhanceSelector.c");
                        SubselectorObj->setLocation(Location);
                        SubselectorObj->setVehicle(vehicle);
                    }
                    break;
                }
                case "discard cargo":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/"
                        "dropCargoSelector.c");
                    SubselectorObj->setLocation(Location);
                    break;
                }
                case "repair":
                {
                    object vehicle = Data[selection]["vehicle"];
                    int current = objectp(vehicle) ?
                        vehicle->getCurrentStructure() : 0;
                    int maximum = objectp(vehicle) ?
                        vehicle->getMaxStructure() : 0;
                    int cost = (maximum - current) * 5;
                    object vehicleMgmt = getService("vehicleManagement");

                    if (objectp(vehicleMgmt) &&
                        vehicleMgmt->repairVehicle(User, vehicle, Location))
                    {
                        string vehicleName = vehicle->query("name") ||
                            "Vehicle";
                        tell_object(User, configuration->decorate(
                            sprintf("%s has been fully repaired for "
                                "%d gold.", vehicleName, cost),
                            "success", "quests",
                            colorConfiguration) + "\n");
                    }
                    else
                    {
                        string failureMessage =
                            (getService("trading")->getTradingCash(User) <
                                cost) ?
                            "You cannot afford this repair." :
                            "This vehicle can no longer be repaired here.";
                        tell_object(User, configuration->decorate(
                            failureMessage,
                            "failure", "selector",
                            colorConfiguration) + "\n");
                    }
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
                case "sell":
                {
                    object vehicle = Data[selection]["vehicle"];
                    int sellPrice = Data[selection]["sell price"];
                    if (objectp(vehicle) &&
                        vehicle->getUsedSpace() == 0)
                    {
                        string vehicleName = vehicle->query("name") ||
                            "Vehicle";
                        if (User->removeVehicle(vehicle))
                        {
                            User->addCash(sellPrice);
                            tell_object(User, configuration->decorate(
                                sprintf("You sold %s for %d gold.",
                                    vehicleName, sellPrice),
                                "success", "quests",
                                colorConfiguration) + "\n");
                        }
                        else
                        {
                            tell_object(User, configuration->decorate(
                                "This vehicle is no longer available for "
                                "sale.",
                                "failure", "selector",
                                colorConfiguration) + "\n");
                        }
                    }
                    else
                    {
                        tell_object(User, configuration->decorate(
                            "Cannot sell this vehicle. Unload "
                            "cargo first.",
                            "failure", "selector",
                            colorConfiguration) + "\n");
                    }
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
            }

            if (SubselectorObj)
            {
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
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
    int ret = objectp(SubselectorObj) || justDisplayedStatus;
    if (justDisplayedStatus)
    {
        justDisplayedStatus = 0;
    }
    return ret;
}
