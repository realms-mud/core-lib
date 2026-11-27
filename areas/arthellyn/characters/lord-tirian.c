//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Lord Tirian Arthellyn");
    short("Lord Tirian Arthellyn, lord of the holding");
    description("Lord Tirian watches the sea from the cliff balcony, "
        "his manner quiet and assured. The roar of the falls carries "
        "through the stone behind him.");
    Gender("male");
    Race("maegenstryd");
    SetUpPersonaOfLevel("aegis guard", 8);
    addConversation(
        "/areas/arthellyn/characters/lord-tirianConversation.c");
}
