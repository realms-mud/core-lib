//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Lorcan Hale");
    short("Lorcan Hale, reeve of Linwaeth");
    description("Lorcan studies the south gate accounts and worries "
        "about finding shelter for everyone before winter.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 4);
    addConversation("/areas/linwaeth/characters/lorcan-haleConversation.c");
    registerEvent(load_object(
        "/areas/linwaeth/quests/winter-for-the-camp-events.c"));
}
