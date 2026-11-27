//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Madoc");
    short("Corporal Madoc Hayle, patrol corporal");
    description("Madoc watches the cooking stones and keeps his "
        "answers shorter than his patrol reports.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("city guard", 4);
    addConversation(
        "/areas/eledhel/hadrath/characters/madocConversation.c");
    registerEvent(
        load_object("/areas/eledhel/hadrath/quests/resident-events.c"));
}
