//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Elena Argalen");
    short("Elena Argalen, eldest daughter");
    description("Elena keeps household accounts at a writing desk in "
        "her room. Her neat columns of figures share the table with "
        "several carefully folded letters.");
    Gender("female");
    Race("maegenstryd");
    addTrait(
        "/lib/instances/traits/background/human/eledhelean/noble/argalen.c");
    addConversation(
        "/areas/argalen-keep/characters/elena/startingConversation.c");
}
