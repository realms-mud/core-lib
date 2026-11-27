//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Elis");
    short("Elis, page of House Hadrath");
    description("Elis watches the riders drill and practices the "
        "Werric oath when the keep is quiet.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 1);
    addConversation(
        "/areas/eledhel/hadrath/characters/elisConversation.c");
}
