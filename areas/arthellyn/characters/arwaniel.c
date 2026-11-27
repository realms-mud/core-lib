//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Arwaniel Arthellyn");
    short("Arwaniel, captain of the Ellivar");
    description("Arwaniel watches the harbour mouth from beside the "
        "Ellivar's berth. She carries a folded sounding line and studies "
        "the wind before answering.");
    Gender("female");
    Race("maegenstryd");
    addConversation(
        "/areas/arthellyn/characters/arwanielConversation.c");
}
