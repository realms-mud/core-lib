//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Hesta Inaeus");
    short("Hesta Inaeus, keeper of the Looming Stag's kitchen");
    description("Hesta keeps the family and the inn fed, and still "
        "wishes the scorched beam would come down before Founding Day.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 5);
    addConversation("/areas/linwaeth/characters/hestaConversation.c");
    registerEvent(
        load_object("/areas/linwaeth/quests/resident-events.c"));
}
