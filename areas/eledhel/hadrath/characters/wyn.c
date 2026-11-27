//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Wyn");
    short("Wyn Tallis, a deserter hiding in the west tower");
    description("Wyn sleeps near a cold beacon basket and listens "
        "for patrols on the ridge.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("light infantry", 4);
    addConversation(
        "/areas/eledhel/hadrath/characters/wynConversation.c");
    registerEvent(
        load_object("/areas/eledhel/hadrath/quests/resident-events.c"));
}
