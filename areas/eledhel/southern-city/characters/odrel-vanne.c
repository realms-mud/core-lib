//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Odrel Vanne");
    short("Odrel Vanne, the south gate toll clerk");
    description("Odrel keeps the gate ledger beside the portcullis. "
        "His careful hand records names, trades, and the carts that "
        "pass beneath the wall.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("grocer", 2);
    addConversation("/areas/eledhel/southern-city/characters/"
        "odrel-vanneConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/southern-city/quests/resident-events.c"));
}
