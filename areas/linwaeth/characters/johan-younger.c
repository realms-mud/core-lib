//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Johan the Younger");
    short("Johan the Younger, farrier and son of the town smith");
    description("Johan checks a horse's shoe before he gives an opinion "
        "about its rider.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 4);
    addConversation(
        "/areas/linwaeth/characters/johan-youngerConversation.c");
    registerEvent(
        load_object("/areas/linwaeth/quests/resident-events.c"));
}
