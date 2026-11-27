//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Basil");
    short("Basil, a gruff Aegis veteran");
    description("Basil is a maegenstryd man of House Dalthren, with "
        "a scarred face, close-set eyes, and the weathered build of "
        "a veteran who has spent too many years on the road. He wears "
        "his Aegis badge without ceremony and studies people as closely "
        "as his folded map. His voice is blunt, dry, and an expert in "
        "crushing hope before it can become a bad plan.");
    Gender("male");
    Race("maegenstryd");
    SetUpPersonaOfLevel("aegis guard", 9);
    addConversation("/areas/minlach/characters/basil/startingConversation.c");
    registerEvent(load_object("/areas/minlach/quests/resident-events.c"));
}
