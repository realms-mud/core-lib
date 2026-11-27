//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Taereth");
    short("Taereth, a Hadrath road patrolman");
    description("Taereth is a steady road patrolman who notes cart ruts, "
        "drainage, and the condition of the watch shelters.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("man-at-arms", 4);
    addConversation("/areas/eledhel/south-rural-route-09/characters/"
        "taerethConversation.c");
}
