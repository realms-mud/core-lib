//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Corlis");
    short("Corlis, leatherworker of the royal ward");
    description("Corlis cuts and repairs sturdy leather goods for "
        "households, riders, and travelers crossing the capital.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 6);
    addConversation(
        "/areas/eledhel/central-city/characters/leatherworkerConversation.c");
}
