//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Brother Caddock");
    short("Brother Caddock, keeper of the roadside shrine");
    description("Brother Caddock tends the small shrine beneath the "
        "south wall and keeps its memorial candles trimmed.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("priest", 2);
    addConversation(
        "/areas/eledhel/southern-rural/characters/brother-caddockConversation.c");
}
