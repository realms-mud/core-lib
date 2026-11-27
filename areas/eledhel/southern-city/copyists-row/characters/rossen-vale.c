//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Rossen Vale");
    short("Rossen Vale, a bookbinder");
    description("Rossen mends split seams and loose boards, keeping "
        "each volume's original marks visible.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("grocer", 3);
    addConversation(
        "/areas/eledhel/southern-city/copyists-row/characters/"
        "rossen-valeConversation.c");
}
