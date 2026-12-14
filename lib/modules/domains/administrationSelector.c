//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;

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
    Type = "Administration Projects";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object Service = getService("domain");
    if (Service)
    {
        Data = Service->getAdministrationMenu(User, Location);
    }
    Data[to_string(sizeof(Data) + 1)] = ([
        "name": "Exit Administration Projects Menu",
        "type": "exit",
        "description": "This option lets you exit the administration "
            "projects menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;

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
        else if (Data[selection]["type"] == "cancel project")
        {
            ret = 0;
            object service = getService("domain");
            string element = Data[selection]["element"];
            if (objectp(service) &&
                function_exists("cancelDomainProject", service) &&
                service->cancelDomainProject(User, Location, element))
            {
                tell_object(User, sprintf("The %s project was cancelled. "
                    "Consumed materials were not refunded.\n",
                    Data[selection]["name"]));
            }
            else
            {
                tell_object(User, "That project could not be cancelled. "
                    "It may have completed or its save outcome may require "
                    "a reconnect.\n");
            }
            setUpUserForSelection();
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
