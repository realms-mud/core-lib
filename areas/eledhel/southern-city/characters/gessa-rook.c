//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Gessa Rook");
    short("Gessa Rook, keeper of the Rook family grocer");
    description("Gessa lays out produce and dry goods with a careful eye "
        "for freshness, fair measures, and what a traveler can carry.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("grocer", 5);
    addConversation(
        "/areas/eledhel/southern-city/characters/"
        "gessa-rookConversation.c");
}
