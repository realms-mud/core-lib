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
    Type = "Hire Henchmen";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object Service = getService("domain");
    if (Service)
    {
        Data = Service->getHiringMenu(User, Location);
    }
    Data[to_string(sizeof(Data) + 1)] = ([
        "name": "Exit Hiring Menu",
        "type": "exit",
        "description": "This option lets you exit the hiring menu.\n",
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
        else if (Data[selection]["type"] == "hire")
        {
            object worker = User->hireDomainHenchman(Location,
                Data[selection]["profession"], Data[selection]["rating"]);
            if (objectp(worker))
            {
                string article = Data[selection]["rating"] == "apprentice" ?
                    "an" : "a";
                tell_object(User, sprintf("You recruit %s as %s %s %s for "
                    "%d gold.\n", worker->Name(), article,
                    Data[selection]["rating"], Data[selection]["profession"],
                    Data[selection]["cost"]));
            }
            else
            {
                tell_object(User, "Recruitment failed. Confirm that you "
                    "own this holding, have learned Basic Hiring, and have "
                    "enough personal funds.\n");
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
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}
