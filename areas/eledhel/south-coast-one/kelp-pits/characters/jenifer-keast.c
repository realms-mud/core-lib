//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Jenifer Keast");
    short("Jenifer Keast, head of the shore pits");
    description("Jenifer tends the kelp pits and drying racks, keeping "
        "the shore work moving with the tide.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/south-coast-one/kelp-pits/characters/"
        "jenifer-keastConversation.c");
}
