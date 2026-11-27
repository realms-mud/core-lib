//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Wilmot Gatch");
    short("Wilmot Gatch, night-soil carter");
    description("Wilmot tends his cart and the loads of rich soil "
        "destined for the market gardens.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/southern-rural/characters/wilmot-gatchConversation.c");
}
