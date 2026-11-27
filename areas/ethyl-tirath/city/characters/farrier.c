//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Gethen");
    short("Gethen, a city farrier");
    description("Gethen works with a small hammer, keeping his eyes "
        "on the heated shoe rather than the street.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 7);
    addConversation(
        "/areas/ethyl-tirath/city/characters/farrierConversation.c");
}
