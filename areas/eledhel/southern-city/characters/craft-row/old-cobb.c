//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Old Cobb");
    short("Old Cobb, a potter");
    description("Old Cobb shapes bowls and storage jars at the wheel, "
        "then marks each batch before it goes to the kiln. Faren is "
        "learning the trade from him.");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 4);
    addConversation(
        "/areas/eledhel/southern-city/characters/craft-row/"
        "old-cobbConversation.c");
}
