//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Eryn");
    short("Eryn, a harbour hand");
    description("Eryn coils a line on the skiff berth and keeps one eye "
        "on the moving water beyond the break in the granite. Salt has "
        "bleached the cuffs of her work clothes.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("fisherman", 4);
    addConversation(
        "/areas/arthellyn/characters/harbour-handConversation.c");
}
