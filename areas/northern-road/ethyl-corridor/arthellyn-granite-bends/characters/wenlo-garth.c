//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Wenlo Garth");
    short("Wenlo Garth, quarry master");
    description("Wenlo keeps the quarry's tally slate tucked beneath one "
        "arm. Stone dust has settled into the creases of his work coat, "
        "and a faint smear of blue paint marks one cuff.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 4);
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/wenlo-garthConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin-events.c"));
}
