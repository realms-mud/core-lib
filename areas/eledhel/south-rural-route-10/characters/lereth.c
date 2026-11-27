//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Lereth");
    short("Lereth, a keeper of the Llenadur wool tally");
    description("Lereth carries the shared-pasture tally between the "
        "drovers and the wool market.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/eledhel/south-rural-route-10/characters/"
        "lerethConversation.c");
}
