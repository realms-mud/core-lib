//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Wat");
    short("Wat, a young runner");
    description("Wat crouches on a raised shelf above the outfall channel. "
        "He keeps looking west, listening for the sound of someone "
        "following him.");
    addAlias("runner");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("forester", 1);
    addConversation("/areas/eledhel/under-city/southern-drains/"
        "characters/watConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/under-city/southern-drains/quests/"
        "resident-events.c"));
}
