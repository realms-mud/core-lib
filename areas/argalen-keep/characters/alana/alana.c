//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Alana Argalen");
    short("Alana Argalen, the youngest daughter");
    description("Alana is small for her age, with a bright collection of "
        "sea glass arranged along the windowsill. Several small wooden "
        "animals stand beside the glass, each carefully named.");
    Gender("female");
    Race("maegenstryd");
    addTrait(
        "/lib/instances/traits/background/human/eledhelean/noble/argalen.c");
    addConversation(
        "/areas/argalen-keep/characters/alana/startingConversation.c");
    registerEvent(load_object(
        "/areas/argalen-keep/quests/resident-events.c"));
}
