//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Hobb Reddy");
    short("Hobb Reddy, picket guard");
    description("Hobb keeps the picket gate and checks the names of "
        "travelers coming from the manor road.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("aegis guard", 3);
    addConversation(
        "/areas/eledhel/southern-rural/characters/hobb-reddyConversation.c");
}
