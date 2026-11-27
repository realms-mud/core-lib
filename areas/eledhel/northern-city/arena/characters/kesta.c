//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Kesta");
    short("Kesta the Wall, arena champion");
    description("A retired dockhand turned champion, Kesta is broad-"
        "shouldered, calm, and careful not to make a practice bout "
        "more dangerous than it needs to be.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("brawler", 12);
    addConversation(
        "/areas/eledhel/northern-city/arena/characters/kestaConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/northern-city/arena/quests/resident-events.c"));
}
