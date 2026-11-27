//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Hardwin Vell");
    short("Hardwin Vell, Master of the Lists");
    description("Hardwin keeps the arena's bout ledger and watches for "
        "anyone trying to turn a public contest into a fixed one.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("man-at-arms", 10);
    addConversation("/areas/eledhel/northern-city/arena/characters/"
        "hardwin-vellConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/northern-city/arena/quests/resident-events.c"));
}
