//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Maerin Dal");
    short("Maerin Dal, the cove guide");
    description("Maerin is a weathered fisher who guides travellers "
        "between the last landing and the inland road. She reads the "
        "tide by the colour of the kelp and keeps a dry fire ready "
        "for anyone caught in coastal rain.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("archer", 4);
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/characters/"
        "maerin-dalConversation.c");
}
