//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Registrar Haldis Venn");
    short("Registrar Haldis Venn, keeper of the Wall Roll");
    description("Haldis guards the Old City's residency register and "
        "insists that corrections be supported by evidence, not pity.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("grocer", 3);
    addConversation(
        "/areas/eledhel/central-city/characters/registrar-haldisConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/central-city/quests/resident-events.c"));
}
