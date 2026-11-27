//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Mairen Thal");
    short("Mairen Thal, the bend signaler");
    description("Mairen watches the road from a sheltered shelf above "
        "the granite bends. A blue band bearing House Arthellyn's mark "
        "is tied around her left arm; signal flags are rolled in a "
        "weatherproof case beside her.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("archer", 3);
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/mairen-thalConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/road-signal-events.c"));
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin-events.c"));
}
