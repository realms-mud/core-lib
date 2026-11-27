//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Mireth");
    short("Mireth, a sheep farmer of the Linwaeth commons");
    description("Mireth checks the hurdles and keeps her flock clear "
        "of the King's Road. Her brother Oren weighs fleeces at the "
        "Linwaeth approach, and she worries that their shared trough "
        "has made his latest count look like a theft.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 5);
    addConversation(
        "/areas/eledhel/south-rural-route-17/characters/"
        "mirethConversation.c");
}
