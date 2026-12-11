//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private int packageChosen = 0;

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Choose a starting package for your trading company";
    Type = "Trading Company";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([
        "1": ([
            "name": "Working Capital (400 gold, 5,000 gold debt)",
            "type": "package",
            "choice": 1,
            "description": "Begin with 400 gold and 5,000 gold in debt.",
            "canShow": 1
        ]),
        "2": ([
            "name": "Debt-Free (no cash, no debt)",
            "type": "package",
            "choice": 2,
            "description": "Begin without cash or debt.",
            "canShow": 1
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int result = 0;

    if (User && member(Data, selection) && Data[selection]["canShow"])
    {
        if (getService("trading")->setupStartingChoice(User,
            Data[selection]["choice"]))
        {
            packageChosen = 1;
            result = 1;
        }
        else
        {
            tell_object(User,
                "A starting trading package could not be established.\n");
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int choiceWasMade()
{
    return packageChosen;
}

