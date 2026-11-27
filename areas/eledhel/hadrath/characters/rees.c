//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Rees");
    short("Rees Cotter, keeper of the garrison orchard");
    description("Rees watches wasps circle the fallen apples and "
        "keeps the remounts out of the best cider trees.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/hadrath/characters/reesConversation.c");
}
