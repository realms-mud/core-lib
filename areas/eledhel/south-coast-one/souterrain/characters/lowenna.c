//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Lowenna");
    short("Lowenna, Tiriel's daughter");
    description("Lowenna makes ewe's-milk cheese in the cool chambers "
        "beneath her father's sheep holding.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/south-coast-one/souterrain/characters/"
        "lowennaConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/south-coast-one/souterrain/quests/"
        "behind-the-cheese-events.c"));
}
