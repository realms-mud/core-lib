//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Grubb");
    addAlias("night porter");
    short("Grubb, the museum night porter");
    description("Grubb keeps the museum after closing and checks the "
        "roof walk whenever wind rattles the skylight.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("city guard", 1);
    addConversation(
        "/areas/eledhel/northern-city/museum/characters/"
        "grubbConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/northern-city/museum/quests/"
        "weeping-figurehead-events.c"));
}
