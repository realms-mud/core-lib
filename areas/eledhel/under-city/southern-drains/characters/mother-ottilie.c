//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Mother Ottilie");
    short("Mother Ottilie, a Drainwarden");
    description("Mother Ottilie keeps a chalk tally of flood levels and "
        "small repairs. She listens before blaming anyone for the water.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("city guard", 2);
    addConversation("/areas/eledhel/under-city/southern-drains/"
        "characters/mother-ottilieConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/under-city/southern-drains/quests/"
        "resident-events.c"));
}
