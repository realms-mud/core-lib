//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Sissel");
    short("Sissel, the laundress's daughter");
    description("Sissel folds the clean linen and keeps glancing toward "
        "the old lantern chapel.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 1);
    addConversation(
        "/areas/eledhel/southern-rural/characters/sisselConversation.c");
}
