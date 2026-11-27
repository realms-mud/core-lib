//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Tam Ostry");
    short("Tam Ostry, the lift apprentice");
    description("Tam counts rivets at the workshop bench, keeping a "
        "careful tally beside Corven's tool roll.");
    Gender("male");
    Race("human");
    addConversation(
        "/areas/arthellyn/characters/tam-ostryConversation.c");
}
