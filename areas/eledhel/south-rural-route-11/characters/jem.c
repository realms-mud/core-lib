//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Jem Calloway");
    short("Jem Calloway, Llenadur's wool weigh-master");
    description("Jem checks the common measure and keeps the wool-market "
        "ledger for the drovers.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/south-rural-route-11/characters/"
        "jemConversation.c");
    registerEvent(
        load_object("/areas/eledhel/hadrath/quests/resident-events.c"));
}
