//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Select a holding to manage.";
    Type = "Domain Holdings";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    int counter = 1;

    foreach (string location in User->getPlayerHoldingLocations())
    {
        Data[to_string(counter++)] = ([
            "name": location,
            "type": "holding",
            "location": location,
            "description": sprintf("Manage your holding at %s.\n",
                location),
            "canShow": 1
        ]);
    }

    if (counter == 1)
    {
        Description = "You do not own any domain holdings.";
    }
    else
    {
        Description = "Select a holding to manage.";
    }

    Data[to_string(counter)] = ([
        "name": "Exit Domain Management",
        "type": "exit",
        "description": "Exit the domain management menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;

    if (User && member(Data, selection))
    {
        ret = (Data[selection]["type"] == "exit") ||
            (selection == "abort");

        if (!ret && Data[selection]["canShow"] &&
            Data[selection]["type"] == "holding")
        {
            SubselectorObj =
                clone_object("/lib/modules/domains/seneschalSelector.c");
            SubselectorObj->setLocation(Data[selection]["location"]);
            move_object(SubselectorObj, User);
            SubselectorObj->registerEvent(this_object());
            SubselectorObj->initiateSelector(User);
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
