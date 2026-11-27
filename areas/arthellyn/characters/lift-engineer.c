//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Corven");
    short("Corven, the lift engineer");
    description("Corven checks the lift's pins and counterweight marks "
        "with the patient care of a craftsperson. A leather roll of "
        "measuring tools rests open on the bench.");
    Gender("male");
    Race("dwarf");
    SetUpPersonaOfLevel("blacksmith", 5);
    addConversation(
        "/areas/arthellyn/characters/lift-engineerConversation.c");
    registerEvent(load_object(
        "/areas/arthellyn/quests/lift-repair-events.c"));
}
