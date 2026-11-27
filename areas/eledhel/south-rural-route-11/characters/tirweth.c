//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Tirweth");
    short("Tirweth, a keeper of the common flock");
    description("Tirweth walks the shared grazing strips and checks that "
        "the boundary hurdles have not fallen into the King's Road.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/south-rural-route-11/characters/"
        "tirwethConversation.c");
}
