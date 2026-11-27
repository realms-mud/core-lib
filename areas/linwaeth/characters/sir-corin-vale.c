//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Sir Corin Vale");
    short("Sir Corin Vale, tutor of the Werric squires");
    description("Corin studies a practice blade as carefully as a "
        "battlefield map, listening for a flaw before he trusts it.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("werric knight", 7);
    addConversation(
        "/areas/linwaeth/characters/sir-corin-valeConversation.c");
    registerEvent(
        load_object("/areas/linwaeth/quests/grain-and-knot-events.c"));
}
