//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Hester Vail");
    short("Hester Vail, quartermaster of Hadrath Watch");
    description("Hester checks the stores before the next patrol goes "
        "out, measuring every ration against the stable's needs.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("city guard", 4);
    addConversation(
        "/areas/eledhel/hadrath/characters/hesterConversation.c");
}
