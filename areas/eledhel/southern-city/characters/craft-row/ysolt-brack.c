//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ysolt Brack");
    short("Ysolt Brack, a dyer");
    description("Ysolt keeps a slate beside every vat and matches each "
        "finished length to its recorded color and batch. Ossen carries "
        "the prepared cloth to the street counter.");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 4);
    addConversation(
        "/areas/eledhel/southern-city/characters/craft-row/"
        "ysolt-brackConversation.c");
}
