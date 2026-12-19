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
    Type = "Resources and Holdings";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object Service = getService("domain");
    if (Service)
    {
        Data = Service->getHoldingsMenu(User, Location);
    }
    Description = stringp(Location) ?
        sprintf("Manage resource stock for %s.", Location) :
        "Manage resource stock for your holding.";
    Data[to_string(sizeof(Data) + 1)] = ([
        "name": "Exit Resources and Holdings Menu",
        "type": "exit",
        "description": "This option lets you exit the resources "
            "and holdings menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isHoldingsActionAvailable(string type,
    string siteIdentity)
{
    int ret = 0;
    object service = getService("domain");

    if (User && objectp(service))
    {
        mapping currentMenu = service->getHoldingsMenu(User, Location);
        foreach (string key, mapping option in currentMenu)
        {
            if (option["type"] == type &&
                (type != "resource site stock" ||
                    option["site identity"] == siteIdentity))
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

    if (User && member(Data, selection))
    {
        string type = Data[selection]["type"];
        if (type == "exit" || selection == "abort")
        {
            ret = 1;
        }
        else if (type == "status")
        {
            tell_object(User,
                format(Data[selection]["description"], 78));
            ret = 0;
        }
        else if (member(({ "facility stock", "resource site stock",
            "domain storehouse" }), type) >= 0)
        {
            string siteIdentity = Data[selection]["site identity"];
            if (isHoldingsActionAvailable(type, siteIdentity))
            {
                if (type == "facility stock" ||
                    type == "resource site stock")
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/facilityStockSelector.c");
                    SubselectorObj->setLocation(Location);
                    if (type == "resource site stock")
                    {
                        SubselectorObj->setResourceSiteIdentity(
                            siteIdentity);
                    }
                }
                else
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/domainStorehouseSelector.c");
                    SubselectorObj->setLocation(Location);
                }
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
            else
            {
                tell_object(User, "That resource action is no longer "
                    "available for this holding.\n");
            }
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
