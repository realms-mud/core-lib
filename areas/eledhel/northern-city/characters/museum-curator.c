//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Osric Fallow");
    addAlias("Mereth");
    short("Osric Fallow, the museum curator");
    description("Osric checks the display cases and defends the museum's "
        "small collection from those who would move it elsewhere.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("grocer", 4);
    addConversation(
        "/areas/eledhel/northern-city/characters/"
        "museum-curatorConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/northern-city/museum/quests/"
        "weeping-figurehead-events.c"));
}
