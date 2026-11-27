//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Dunstan Clay");
    short("Dunstan Clay, guard at Linwaeth's south gate");
    description("Dunstan keeps his lantern low and answers questions "
        "about the night road before anyone asks them.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("city guard", 4);
    addConversation("/areas/linwaeth/characters/dunstan-clayConversation.c");
}
