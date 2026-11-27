//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
protected void addGardenClue(string name, string event, string account)
{
    addInvestigationClue(name,
        "/areas/northern-road/north-gate/quests/water-for-gardens.c",
        event, account);
}
