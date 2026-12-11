//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

private nomask string crewAssignmentName(object user, mapping currentCrew,
    string slot)
{
    string ret = "unassigned";
    if (member(currentCrew, slot))
    {
        object worker = user->getHenchmanById(currentCrew[slot]);
        if (!objectp(worker))
        {
            worker = user->getHenchman(currentCrew[slot]);
        }
        ret = objectp(worker) ? worker->short() : "unavailable";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping crewPositionEntries(object user, mapping slots,
    mapping currentCrew, int counter)
{
    mapping ret = ([]);
    foreach (string slot in m_indices(slots))
    {
        if (slots[slot] == "henchman")
        {
            string assignment = crewAssignmentName(user, currentCrew, slot);
            ret[to_string(counter++)] = ([
                "name": sprintf("Manage %s Position (%s)",
                    capitalize(slot), assignment),
                "type": "crew_slot",
                "slot": slot,
                "description": sprintf(
                    "Assign or reassign crew to the %s position.\n", slot),
                "canShow": 1
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping unassignCrewMenuEntry(object user,
    mapping currentCrew, string slotType, int counter)
{
    mapping ret = ([]);
    if (member(currentCrew, slotType))
    {
        string currentId = currentCrew[slotType];
        object currentWorker = user->getHenchmanById(currentId);
        ret[to_string(counter)] = ([
            "name": sprintf("Unassign %s",
                objectp(currentWorker) ? currentWorker->short() :
                    "unavailable crew"),
            "type": "unassign",
            "henchman": currentId,
            "slot": slotType,
            "description": "Release the current crew member from this slot.",
            "canShow": 1
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping availableCrewMenuEntries(object user,
    string location, string slotType, int counter)
{
    mapping ret = ([]);
    mapping available = user->getHenchmenAtLocation(location);
    foreach (string key in m_indices(available))
    {
        object worker = available[key];
        if (objectp(worker) && worker->activity() == "idle")
        {
            ret[to_string(counter++)] = ([
                "name": sprintf("Assign %s", worker->short()),
                "type": "assign",
                "henchman": key,
                "slot": slotType,
                "description": sprintf("Assign %s to the %s position.\n",
                    worker->short(), slotType),
                "canShow": 1
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping crewHireMenuEntries(object user, int counter)
{
    mapping ret = ([]);
    ret[to_string(counter++)] = ([
        "name": "Hire Sailor (1000 gold)",
        "type": "hire",
        "henchman type": "sailor",
        "cost": 1000,
        "description": "Hire a new sailor for your crew.\n",
        "canShow": getService("trading")->getTradingCash(user) >= 1000
    ]);
    ret[to_string(counter++)] = ([
        "name": "Hire Marine (1500 gold)",
        "type": "hire",
        "henchman type": "marine",
        "cost": 1500,
        "description": "Hire a marine to defend your vessel.\n",
        "canShow": getService("trading")->getTradingCash(user) >= 1500
    ]);
    ret[to_string(counter)] = ([
        "name": "Back to Crew Positions",
        "type": "back",
        "description": "Choose a different vehicle crew position.",
        "canShow": 1
    ]);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping crewSlotEntries(object user, string location,
    string slotType, mapping currentCrew, int counter)
{
    mapping ret = unassignCrewMenuEntry(user, currentCrew, slotType, counter);
    counter += sizeof(ret);
    mapping available = availableCrewMenuEntries(user, location, slotType,
        counter);
    ret += available;
    counter += sizeof(available);
    ret += crewHireMenuEntries(user, counter);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getCrewAssignmentMenu(object user, object vehicle,
    string location, string slotType)
{
    mapping ret = ([]);
    if (objectp(user) && objectp(vehicle))
    {
        mapping blueprint = getService("vehicle")->queryVehicleBlueprint(
            vehicle->query("vehicle type"));
        mapping slots = blueprint["slots"] || ([]);
        mapping currentCrew = vehicle->getCrew();
        if (!slotType)
        {
            ret["1"] = ([
                "name": "View Current Crew",
                "type": "view",
                "description":
                    "Display current crew assignments and their "
                    "effectiveness.\n",
                "canShow": 1
            ]);
            ret += crewPositionEntries(user, slots, currentCrew, 2);
        }
        else if (member(slots, slotType) && slots[slotType] == "henchman")
        {
            ret = crewSlotEntries(user, location, slotType, currentCrew, 1);
        }
    }
    return ret;
}
