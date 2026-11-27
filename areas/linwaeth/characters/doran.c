//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Doran Inaeus");
    short("Doran Inaeus, brewer at the Looming Stag");
    description("Doran watches the casks in the cellar and knows "
        "which floorboards were laid before the inn was rebuilt.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 4);
    addConversation("/areas/linwaeth/characters/doranConversation.c");
    registerEvent(
        load_object("/areas/linwaeth/quests/resident-events.c"));
}
