//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Hanna Lendral");
    short("Hanna Lendral, keeper of the cairn");
    description("Hanna tends the stones for her brother and the two "
        "Aegis who died with him. She asks visitors for remembrance, "
        "not vengeance.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/south-coast-one/characters/"
        "hanna-lendralConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/south-coast-one/quests/"
        "say-his-name-events.c"));
}
