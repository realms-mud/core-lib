//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Sister Caelwen");
    short("Sister Caelwen, keeper of the church cistern");
    description("Sister Caelwen wears a plain blue mantle, its cuffs "
        "faded from years of tending the hospice and keeping the cistern "
        "ledger. She speaks gently and listens closely.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("priest", 3);
    addConversation(
        "/areas/eledhel/southern-city/characters/"
        "sister-caelwenConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/quests/"
        "resident-events.c"));
    registerEvent(load_object(
        "/areas/eledhel/southern-city/quests/pier-lamp-events.c"));
}
