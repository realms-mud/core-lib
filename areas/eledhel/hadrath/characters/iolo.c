//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Iolo Brack");
    short("Iolo Brack, steward of House Hadrath");
    description("Iolo keeps the household accounts and writes to the "
        "family at court about the riders' overdue silver.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/ioloConversation.c");
}
