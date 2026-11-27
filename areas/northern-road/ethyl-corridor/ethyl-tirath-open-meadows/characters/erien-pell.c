//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Erien Pell");
    short("Erien Pell, a croft worker");
    description("Erien's linen sleeves are rolled above sturdy leather "
        "gloves, and bits of oat straw cling to her apron. She works "
        "between the garden beds and a low stone wall, setting each "
        "tool back where the next hand can find it.");
    Gender("female");
    Race("elf");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/"
        "characters/erien-pellConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/"
        "quests/resident-events.c"));
}
