//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Sergeant Brice Calder");
    short("Sergeant Brice Calder, an Aegis caravan escort");
    description("Calder escorts arms caravans to Anor. Each time the "
        "road brings him past the cairn, he adds a stone.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("swordsman", 4);
    addConversation(
        "/areas/eledhel/south-coast-one/characters/"
        "sergeant-brice-calderConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/south-coast-one/quests/"
        "say-his-name-events.c"));
}
