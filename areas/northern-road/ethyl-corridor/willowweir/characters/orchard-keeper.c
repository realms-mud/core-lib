//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Maren Vail");
    short("Maren Vail, keeper of the upper orchard");
    description("Maren keeps the press keys on a cord at her belt. "
        "A line of apple crates stands under the eaves, each marked "
        "with the household and the date it was brought in.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/northern-road/ethyl-corridor/willowweir/characters/"
        "orchard-keeperConversation.c");
}
