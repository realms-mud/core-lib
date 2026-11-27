//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ilsa Garth");
    short("Ilsa Garth, quarry stone-dresser");
    description("Ilsa dresses cut granite beside the broken cart. She "
        "keeps her tools in a neat row and watches the road whenever "
        "the quarry cart passes.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 3);
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/ilsa-garthConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin-events.c"));
}
