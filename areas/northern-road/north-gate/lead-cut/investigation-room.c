//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

protected void addLeadCutClue(string name, string event, string account)
{
    addInvestigationClue(name,
        "/areas/northern-road/north-gate/lead-cut/quests/"
        "lead-on-the-roofs.c",
        event, account);
}
