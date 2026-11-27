//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
protected void addClue(string name, string event, string account)
{
    addInvestigationClue(name,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/quests/"
        "ford-gauge.c", event, account);
}
