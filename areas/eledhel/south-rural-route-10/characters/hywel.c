//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Hywel Dace");
    short("Hywel Dace, Hadrath's count-reeve");
    description("Hywel keeps the road tally and checks the split sticks "
        "against the Count House record.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/south-rural-route-10/characters/"
        "hywelConversation.c");
    registerEvent(
        load_object("/areas/eledhel/hadrath/quests/resident-events.c"));
}
