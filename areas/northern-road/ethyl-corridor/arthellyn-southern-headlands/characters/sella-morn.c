//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Sella Morn");
    short("Sella Morn, keeper of the headland waystop");
    description("Sella is a sturdy human woman with grey braided hair "
        "and a warm wool coat. She keeps the common room, records road "
        "conditions, and gives a dry bed to travelers caught by a "
        "sudden change in weather.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 4);
    addTrait("/lib/instances/traits/personality/patient.c");
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "sella-mornConversation.c");
}
