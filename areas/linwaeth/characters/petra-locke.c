//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Petra Locke");
    short("Petra Locke, clerk in Kell's cart yard");
    description("Petra writes each instruction twice: once in the yard's "
        "book and once in a narrow notebook she keeps close.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation("/areas/linwaeth/characters/petra-lockeConversation.c");
    registerEvent(
        load_object("/areas/linwaeth/quests/kell-yard-events.c"));
}
