//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private string WorkerType;
private int QuantityNeeded;
private int Duration;
private mapping Selections = ([]);
private mapping PendingHire = 0;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setQuantityNeeded(int quantity)
{
    QuantityNeeded = quantity;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setDuration(int duration)
{
    Duration = duration;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setWorkerType(string type)
{
    WorkerType = type;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string WorkerType()
{
    return WorkerType;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping Selections()
{
    return Selections + ([]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    SuppressColon = 1;
    NumColumns = 2;
    Description = "Assign Workers";
    Type = "Vehicle Enhancement";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    if (mappingp(PendingHire))
    {
        Description = sprintf("Confirm Hiring %s:\n"
            "Hire a new %s for %d gold? This hire is a separate paid "
            "action and remains in your roster if you leave worker "
            "assignment.",
            capitalize(WorkerType), WorkerType, PendingHire["cost"]);
        Data = ([
            "1": ([
                "name": "Confirm Hire",
                "type": "confirm hire",
                "canShow": 1
            ]),
            "2": ([
                "name": "Cancel Hire",
                "type": "cancel hire",
                "canShow": 1
            ])
        ]);
    }
    else
    {
        Description = "Assign Workers:\n" +
            configuration->decorate(
                format(sprintf("From this menu, you can select the "
                    "%s who will be working on your vehicle "
                    "construction project%s.",
                    WorkerType,
                    Location ? sprintf(" at %s", Location) : ""), 78),
                "description", "selector", colorConfiguration);

        Data = ([]);
        int counter = 1;

        if (Location)
        {
            mapping localHenchmen = User->getHenchmenAtLocation(Location);
            if (mappingp(localHenchmen))
            {
                foreach (string name in m_indices(localHenchmen))
                {
                    object henchman = localHenchmen[name];
                    if (objectp(henchman))
                    {
                        string henchType = henchman->query("type") ||
                            henchman->Title() || "laborer";
                        int isCorrectType =
                            (lower_case(henchType) ==
                                lower_case(WorkerType));
                        int isBusy =
                            (henchman->activity() != "idle");
                        int isSelected =
                            member(Selections, name);

                        if (isCorrectType)
                        {
                            Data[to_string(counter++)] = ([
                                "name": sprintf("%-25s",
                                    henchman->short()),
                                "type": name,
                                "data": henchman,
                                "is disabled": isBusy && !isSelected,
                                "is remote": 0,
                                "cost": 0,
                                "description": sprintf("Assign %s to "
                                    "this construction project.\n",
                                    henchman->short()),
                                "canShow": 1
                            ]);
                        }
                    }
                }
            }
        }

        int hireCost = 500 + (Duration / 2);
        Data[to_string(counter++)] = ([
            "name": sprintf("%-25s",
                sprintf("Hire %s (%d gold)",
                    capitalize(WorkerType), hireCost)),
            "type": "hire worker",
            "cost": hireCost,
            "duration": Duration,
            "is disabled": getService("trading")->getTradingCash(User) <
                hireCost,
            "description": sprintf("Hire a new %s for %d gold.\n",
                WorkerType, hireCost),
            "canShow": 1
        ]);

        Data[to_string(counter++)] = ([
            "name": sprintf("%-25s", "Confirm Selections"),
            "type": "confirm",
            "is disabled": sizeof(Selections) < QuantityNeeded,
            "description": "Confirm worker selections and return.\n",
            "canShow": 1
        ]);

        Data[to_string(counter++)] = ([
            "name": sprintf("%-25s", "Exit Worker Selection"),
            "type": "exit",
            "description": "Return without making changes.\n",
            "canShow": 1
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string additionalInstructions()
{
    int needed = QuantityNeeded - sizeof(Selections);
    return sprintf("You have %d worker%s left to assign.\n", needed,
        needed == 1 ? "" : "s");
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string displayDetails(string choice)
{
    string ret = sprintf("%7s", "");

    if ((Data[choice]["type"] == "hire worker") &&
        Data[choice]["is disabled"])
    {
        ret = sprintf("%-7s",
            (User->colorConfiguration() == "none") ?
            "low $" : "");
    }
    else if ((Data[choice]["type"] == "confirm") &&
        Data[choice]["is disabled"])
    {
        ret = sprintf("%-7s",
            (User->colorConfiguration() == "none") ?
            "N/A" : "");
    }
    else if (Data[choice]["is disabled"])
    {
        ret = configuration->decorate(sprintf("%-7s", "busy"),
            "choice disabled", "selector", colorConfiguration);
    }
    else if (member(m_indices(Selections),
        Data[choice]["type"]) > -1)
    {
        ret = configuration->decorate(sprintf("%-7s",
            (User->charsetConfiguration() == "unicode") ?
                "   (\u2020) " : "   (*) "),
            "selected", "selector", colorConfiguration);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    string choiceColor = ((member(Data[choice], "is disabled") &&
        Data[choice]["is disabled"]) ||
        ((QuantityNeeded == sizeof(Selections)) &&
            member(Data[choice], "data") &&
            !member(Selections, Data[choice]["type"]))) ?
        "choice disabled" : "choice enabled";

    return sprintf("[%s]%s - %s%s",
        configuration->decorate("%s", "number", "selector",
            colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-25s", choiceColor, "selector",
            colorConfiguration),
        displayDetails(choice));
}

/////////////////////////////////////////////////////////////////////////////
private nomask void prepareHireConfirmation(string selection)
{
    int cost = Data[selection]["cost"];

    if (getService("trading")->getTradingCash(User) >= cost)
    {
        PendingHire = ([
            "cost": cost,
            "duration": Duration
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void confirmHire()
{
    mapping result = getService("vehicleManagement")->
        hireConstructionWorker(User, Location, WorkerType,
            PendingHire["duration"]);
    PendingHire = 0;

    if (mappingp(result) && result["success"] &&
        objectp(result["worker"]))
    {
        object worker = result["worker"];
        string rosterId = worker->rosterId();
        Selections[rosterId] = ([
            "object": worker,
            "worker id": rosterId,
            "worker name": worker->short(),
            "level": 1
        ]);
        tell_object(User, configuration->decorate(
            sprintf("You hired %s for %d gold.\n", worker->short(),
                result["cost"]),
            "success", "quests", colorConfiguration));
    }
    else
    {
        tell_object(User, configuration->decorate(
            mappingp(result) && stringp(result["reason"]) ?
                result["reason"] :
                "The worker could not be hired.\n",
            "failure", "selector", colorConfiguration) + "\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        ret = (Data[selection]["type"] == "exit") ||
            (selection == "abort");

        if (ret)
        {
            PendingHire = 0;
            Selections = ([]);
        }
        else if (Data[selection]["type"] == "cancel hire")
        {
            PendingHire = 0;
            setUpUserForSelection();
            tell_object(User, displayMessage());
        }
        else if (Data[selection]["type"] == "confirm hire")
        {
            confirmHire();
            setUpUserForSelection();
            tell_object(User, displayMessage());
        }
        else
        {
            if (!Data[selection]["is disabled"] &&
                Data[selection]["type"] == "confirm")
            {
                ret = 1;
            }
            else if (!Data[selection]["is disabled"])
            {
                if ((Data[selection]["type"] == "hire worker") &&
                    (QuantityNeeded > sizeof(Selections)))
                {
                    prepareHireConfirmation(selection);
                    if (mappingp(PendingHire))
                    {
                        setUpUserForSelection();
                        tell_object(User, displayMessage());
                    }
                }
                else if (!member(Selections,
                    Data[selection]["type"]) &&
                    (QuantityNeeded > sizeof(Selections)))
                {
                    object worker = Data[selection]["data"];
                    Selections[Data[selection]["type"]] = ([
                        "object": worker,
                        "worker id": Data[selection]["type"],
                        "worker name": worker->short(),
                        "level": 1
                    ]);
                }
                else
                {
                    m_delete(Selections,
                        Data[selection]["type"]);
                }
                setUpUserForSelection();
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    return 0;
}
