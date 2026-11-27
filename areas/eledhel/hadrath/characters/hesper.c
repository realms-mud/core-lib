//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Hesper");
    short("Hesper Millward, baker of riders' bread");
    description("Hesper tends the oven beside the mill and keeps a "
        "careful account of what the watch eats.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/hesperConversation.c");
}
