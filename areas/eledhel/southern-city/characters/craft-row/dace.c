//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Dace");
    short("Dace, a carpenter");
    description("Dace cuts beams and frames for boats, keeping the "
        "offcuts sorted by length. Edril brings measurements from the "
        "shipyard before a new frame is started.");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 4);
    addConversation(
        "/areas/eledhel/southern-city/characters/craft-row/"
        "daceConversation.c");
}
