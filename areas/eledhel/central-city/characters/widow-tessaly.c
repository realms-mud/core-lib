//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Widow Tessaly");
    short("Widow Tessaly, a former lamplighter's wife");
    description("Tessaly has lived on Lantern Row for thirty years. "
        "Since her husband's death, the Wall Roll lists her house as "
        "vacant, and a neighbor has asked to buy it.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/central-city/characters/widow-tessalyConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/central-city/quests/resident-events.c"));
}
