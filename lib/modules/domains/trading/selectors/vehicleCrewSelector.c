//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private object Vehicle;
private string SlotType;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setVehicle(object vehicle)
{
    Vehicle = vehicle;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setSlotType(string slotType)
{
    SlotType = slotType;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    Description = "Assign Crew";
    Type = "Vehicle Crew Assignment";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object vehicleMgmt = getService("vehicleManagement");
    if (vehicleMgmt && objectp(Vehicle))
    {
        Data = vehicleMgmt->getCrewAssignmentMenu(User, Vehicle, Location, SlotType);
    }

    Data[to_string(sizeof(Data) + 1)] = ([
        "name": "Return to Vehicle Menu",
        "type": "exit",
        "description": "This option returns you to the main vehicle menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        object vehicleMgmt = getService("vehicleManagement");
        string type = member(Data, selection) ?
            Data[selection]["type"] : "";
        ret = (type == "exit") || (selection == "abort");

        if (!ret && type == "view")
        {
            if (objectp(vehicleMgmt))
            {
                foreach (string line in vehicleMgmt->getVehicleInfo(
                    User, Vehicle))
                {
                    tell_object(User, line + "\n");
                }
            }
        }
        else if (!ret && type == "crew_slot")
        {
            SlotType = Data[selection]["slot"];
            setUpUserForSelection();
        }
        else if (!ret && type == "back")
        {
            SlotType = 0;
            setUpUserForSelection();
        }
        else if (!ret && member(Data[selection], "henchman"))
        {
            string henchmanId = Data[selection]["henchman"];
            string slot = Data[selection]["slot"];

            if (Data[selection]["type"] == "assign")
            {
                if (objectp(vehicleMgmt) &&
                    vehicleMgmt->assignCrewMember(User, Vehicle, slot,
                        henchmanId, Location))
                {
                    tell_object(User, sprintf(
                        "You have assigned %s to the %s position.",
                        Data[selection]["name"], slot));
                    catch(User->notifyCustomEvent(
                        "onVehicleCrewAssigned"); nolog);
                }
                else
                {
                    tell_object(User, "That worker is already assigned to "
                        "another duty.\n");
                }
                setUpUserForSelection();
            }
            else if (Data[selection]["type"] == "unassign")
            {
                if (objectp(vehicleMgmt) &&
                    vehicleMgmt->unassignCrewMember(User, Vehicle, slot,
                        Location))
                {
                    tell_object(User, sprintf(
                        "You have removed %s from the %s position.",
                        Data[selection]["name"], slot));
                }
                else
                {
                    tell_object(User,
                        "That crew assignment is no longer available.\n");
                }
                setUpUserForSelection();
            }
            ret = -1;
        }
        else if (!ret && Data[selection]["type"] == "hire")
        {
            int cost = Data[selection]["cost"];
            string henchmanType = Data[selection]["henchman type"];
            if (objectp(vehicleMgmt) &&
                vehicleMgmt->hireCrewMember(User, Location, henchmanType,
                    cost))
            {
                tell_object(User, sprintf("You have hired a %s for %d gold.",
                    henchmanType, cost));
            }
            else
            {
                tell_object(User, "This crew member cannot be hired here.");
            }
            setUpUserForSelection();
            ret = -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    if (User)
    {
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}
