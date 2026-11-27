//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Clemence");
    short("Clemence, keeper of the garden rota");
    description("Clemence keeps the seed store and a careful turn book "
        "for the upper gardens and House Erator's lower tenants.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/northern-road/north-gate/market-gardens/characters/"
        "clemenceConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/north-gate/quests/resident-events.c"));
}
