//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Elaren");
    short("Elaren, an Aegis road inspector");
    description("Elaren keeps the eastbound lane clear while "
        "checking cargo lists beneath the canvas awning. Her "
        "sheathed sword rests untouched at her side; her attention "
        "is on names, wheels, and the steady movement of the queue.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("city guard", 5);
    addConversation(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/"
        "inspectorConversation.c");
}
