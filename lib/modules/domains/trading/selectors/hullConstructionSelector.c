//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private object Yard;
private string PendingBlueprint;
private string RequestId;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setYard(object yard)
{
    Yard = yard;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    Description = "Hull Fabrication";
    Type = "Vehicle Hull Construction";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping currentQuote()
{
    object service = getService("vehicleHull");
    mapping ret = ([]);

    if (objectp(service) && objectp(Yard) &&
        stringp(PendingBlueprint))
    {
        ret = service->getHullConstructionQuoteForYard(User,
            PendingBlueprint, Yard, Location);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string requirementSummary(mapping requirements)
{
    string ret = "";
    if (mappingp(requirements))
    {
        string *keys = sort_array(m_indices(requirements),
            (: $1 > $2 :));
        string *entries = ({});
        foreach (string key in keys)
        {
            mixed amount = requirements[key];
            if (mappingp(amount))
            {
                amount = sizeof(amount);
            }
            entries += ({ sprintf("%s %O", key, amount) });
        }
        ret = implode(entries, ", ");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string quoteDescription(mapping quote)
{
    string ret = "The hull is not usable until construction completes.\n";

    if (mappingp(quote) && sizeof(quote))
    {
        ret += sprintf("Materials: %s\nWorkers: %s\nBuild time: %d "
            "seconds\n", requirementSummary(quote["materials"]),
            requirementSummary(quote["workers"]), quote["duration"]);
        if (pointerp(quote["blockers"]) && sizeof(quote["blockers"]))
        {
            ret += "Cannot commission: " +
                implode(quote["blockers"], ", ") + ".\n";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void addHullOptions()
{
    object service = getService("vehicleHull");
    int counter = 1;
    string *blueprintIds =
        getService("vehicle")->queryAllVehicleTypes();

    blueprintIds = sort_array(blueprintIds, (: $1 < $2 :));
    foreach (string blueprintId in blueprintIds)
    {
        mapping blueprint = getService("vehicle")->
            queryVehicleBlueprint(blueprintId);

        if (mappingp(blueprint) &&
            mappingp(blueprint["hull construction"]))
        {
            mapping quote = objectp(service) && objectp(Yard) ?
                service->getHullConstructionQuoteForYard(User, blueprintId,
                    Yard, Location) : ([]);
            string displayName = member(blueprint, "display name") ?
                blueprint["display name"] : capitalize(blueprintId);

            Data[to_string(counter++)] = ([
                "name": "Review " + displayName + " Commission",
                "type": "review",
                "blueprint": blueprintId,
                "quote": quote,
                "description": quoteDescription(quote),
                "canShow": objectp(Yard) && quote["requirements met"]
            ]);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private void addProjectStatus()
{
    mapping projects = function_exists(
        "getHullConstructionProjects", User) ?
        User->getHullConstructionProjects(Location) : ([]);

    if (mappingp(projects) && sizeof(projects))
    {
        int counter = sizeof(Data) + 1;
        Data[to_string(counter)] = ([
            "name": "View Hull Construction Project Status",
            "type": "status",
            "canShow": 1
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void showProjectStatus()
{
    mapping projects = User->getHullConstructionProjects(Location);

    if (mappingp(projects) && sizeof(projects))
    {
        foreach (string requestId, mapping project in projects)
        {
            int remaining = project["construction completion"] - time();
            if (remaining < 0)
            {
                remaining = 0;
            }
            tell_object(User, sprintf("%s: %s (%s)%s\n",
                capitalize(project["blueprint"]), project["status"],
                requestId, project["status"] == "in progress" ?
                    sprintf(", %d seconds remaining", remaining) : ""));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);

    if (stringp(PendingBlueprint))
    {
        mapping quote = currentQuote();
        Description = quoteDescription(quote);
        Data["1"] = ([
            "name": "Confirm Hull Commission",
            "type": "confirm",
            "canShow": quote["requirements met"]
        ]);
        Data["2"] = ([
            "name": "Choose Another Hull",
            "type": "cancel",
            "canShow": 1
        ]);
    }
    else
    {
        Description = "Review the live quote before commissioning. "
            "Materials and workers are reserved only when confirmed.";
        if (objectp(Yard))
        {
            addHullOptions();
        }
        addProjectStatus();
        Data[to_string(sizeof(Data) + 1)] = ([
            "name": "Return to Vehicle Menu",
            "type": "exit",
            "canShow": 1
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    string displayType = Data[choice]["canShow"] ?
        "choice enabled" : "choice disabled";
    return sprintf("%s[%s]%s - %s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector",
            colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-30s", displayType, "selector",
            colorConfiguration),
        displayDetails(choice));
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User && selection == "abort")
    {
        ret = 1;
    }
    else if (User && member(Data, selection) && Data[selection]["canShow"])
    {
        string type = Data[selection]["type"];
        if (type == "exit" || selection == "abort")
        {
            ret = 1;
        }
        else if (type == "review")
        {
            PendingBlueprint = Data[selection]["blueprint"];
            RequestId = sprintf("hull-%d-%d", time(),
                random(1000000000));
            setUpUserForSelection();
            tell_object(User, displayMessage());
        }
        else if (type == "cancel")
        {
            PendingBlueprint = 0;
            RequestId = 0;
            setUpUserForSelection();
            tell_object(User, displayMessage());
        }
        else if (type == "status")
        {
            showProjectStatus();
        }
        else if (type == "confirm")
        {
            object service = getService("vehicleHull");
            mapping result = objectp(service) ?
                service->commissionHull(User, PendingBlueprint, Yard,
                    Location, RequestId) : ([]);

            if (mappingp(result) && result["success"])
            {
                mapping project = result["project"];
                if (project["status"] == "complete")
                {
                    tell_object(User, sprintf(
                        "%s hull is complete and has been delivered.\n",
                        capitalize(project["blueprint"])));
                }
                else
                {
                    int remaining =
                        project["construction completion"] - time();
                    if (remaining < 0)
                    {
                        remaining = 0;
                    }
                    tell_object(User, sprintf(
                        "%s hull commissioned. Construction will complete "
                        "in %d seconds; it is not yet usable.\n",
                        capitalize(project["blueprint"]), remaining));
                }
                ret = 1;
            }
            else
            {
                mapping quote = mappingp(result["quote"]) ?
                    result["quote"] : ([]);
                tell_object(User, "Hull commission rejected. " +
                    quoteDescription(quote));
                PendingBlueprint = 0;
                RequestId = 0;
                setUpUserForSelection();
                tell_object(User, displayMessage());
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
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}
