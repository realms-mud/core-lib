//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Aubret");
    short("Aubret, a glassblower");
    description("Aubret tends the glass furnace and checks every vessel "
        "against the light before it leaves the shop. Mellen brings the "
        "finished work across the street for packing.");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 4);
    addConversation(
        "/areas/eledhel/southern-city/characters/craft-row/"
        "aubretConversation.c");
}
