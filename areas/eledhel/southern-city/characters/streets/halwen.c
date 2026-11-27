//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Halwen");
    short("Halwen, a master wainwright");
    description("Halwen's steel-gray hair is swept from hazel eyes. "
        "She is a pragmatic, patient craftswoman who can hear a "
        "wheel run out of true.");
    Gender("male");
    Race("maegenstryd");
    SetUpPersonaOfLevel("blacksmith", 4);
    addTrait("/lib/instances/traits/eyes/hazel.c");
    addTrait("/lib/instances/traits/hair/steel-gray.c");
    addTrait("/lib/instances/traits/personality/pragmatic.c");
    addTrait("/lib/instances/traits/personality/patient.c");
    addConversation(
        "/areas/eledhel/southern-city/characters/streets/"
        "halwenConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/southern-city/halls-of-justice/quests/"
        "resident-events.c"));
    registerEvent(load_object(
        "/areas/eledhel/southern-city/quests/resident-events.c"));
}
