//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Tarin Venn");
    short("Tarin Venn, keeper of the ford gauge");
    description("Tarin is a road mason who keeps the old gauge house "
        "dry enough to work in. Chalk dust marks his cuffs, and a "
        "coil of measuring cord hangs beside his stone hammer.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 3);
    addConversation(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/"
        "characters/tarin-vennConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/quests/"
        "resident-events.c"));
}
