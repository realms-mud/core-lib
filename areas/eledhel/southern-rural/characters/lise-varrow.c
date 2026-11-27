//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Lise Varrow");
    short("Lise Varrow, onion grower");
    description("Lise checks the onion beds and watches the shared ditch "
        "for a change in its flow.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/southern-rural/characters/lise-varrowConversation.c");
}
