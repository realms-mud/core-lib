//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Naethwen");
    short("Naethwen, a Llenadur carter");
    description("Naethwen repairs her harness beside the stream bridge. "
        "She hauls wool and feed between the shared folds and the market.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation("/areas/eledhel/south-rural-route-10/characters/"
        "naethwenConversation.c");
}
