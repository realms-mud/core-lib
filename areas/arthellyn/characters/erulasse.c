//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Erulasse");
    short("Erulasse, first officer of the Ellivar");
    description("Erulasse keeps the Ellivar's lines coiled and the "
        "weather notes dry. Her attention follows Arwaniel's glance "
        "toward the harbour mouth.");
    Gender("female");
    Race("human");
    addConversation(
        "/areas/arthellyn/characters/erulasseConversation.c");
}
