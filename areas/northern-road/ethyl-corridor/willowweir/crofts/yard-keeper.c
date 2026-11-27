//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Naven");
    short("Naven, keeper of the low crofts");
    description("Naven's sleeve is rolled past a wrist stained "
        "green with bean leaves. She checks the ditch gates before "
        "the evening water is turned through the lower plots.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/"
        "yard-keeperConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/willowweir/quests/"
        "resident-events.c"));
}
