//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Lady Ysmay Argalen");
    short("Lady Ysmay Argalen");
    description("Lady Ysmay keeps her solar in quiet order, with books "
        "and dried herbs arranged beside a window overlooking the keep. "
        "A small smooth stone rests beside the open volume.");
    Gender("female");
    Race("maegenstryd");
    addTrait(
        "/lib/instances/traits/background/human/eledhelean/noble/argalen.c");
    addConversation(
        "/areas/argalen-keep/characters/ysmay/startingConversation.c");
}
