//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
protected void addClue(string name, string quest, string event,
    string account)
{
    addInvestigationClue(name,
        "/areas/eledhel/central-rural/quests/" + quest + ".c",
        event, account);
}
