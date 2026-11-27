//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Jorren Pike");
    short("Jorren Pike, a copyist");
    description("Jorren copies letters and public records with patient "
        "care, marking damaged lines instead of guessing at lost words.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("grocer", 3);
    addConversation(
        "/areas/eledhel/southern-city/copyists-row/characters/"
        "jorren-pikeConversation.c");
}
