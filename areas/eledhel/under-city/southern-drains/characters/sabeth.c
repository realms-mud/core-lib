//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Sabeth");
    short("Sabeth, a city ratcatcher");
    description("Sabeth keeps a narrow sack for the tails she is paid "
        "to collect. She watches the culvert walls as carefully as she "
        "watches the dogs working beside her.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("forester", 2);
    addConversation("/areas/eledhel/under-city/southern-drains/"
        "characters/sabethConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/under-city/southern-drains/quests/"
        "resident-events.c"));
}
