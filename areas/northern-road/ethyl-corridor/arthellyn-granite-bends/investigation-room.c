//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
protected void addClue(string name, string event, string account)
{
    addInvestigationClue(name,
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/bend-signal.c",
        event, account);
}

/////////////////////////////////////////////////////////////////////////////
protected void addLowerPinClue(string name, string event, string account)
{
    addInvestigationClue(name,
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin.c",
        event, account);
}
