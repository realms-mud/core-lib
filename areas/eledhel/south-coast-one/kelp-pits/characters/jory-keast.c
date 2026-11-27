//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Jory Keast");
    short("Jory Keast, old kelp-burner");
    description("Jory has spent a lifetime at the shore pits. He still "
        "remembers the night the trees and the fire were lit.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/south-coast-one/kelp-pits/characters/"
        "jory-keastConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/south-coast-one/quests/"
        "say-his-name-events.c"));
}
