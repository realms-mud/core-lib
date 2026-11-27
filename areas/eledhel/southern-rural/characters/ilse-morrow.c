//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ilse Morrow");
    short("QM-Sergeant Ilse Morrow");
    description("Ilse Morrow checks the First Division's produce "
        "contracts against the estate deliveries.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("aegis guard", 4);
    addConversation(
        "/areas/eledhel/southern-rural/characters/ilse-morrowConversation.c");
}
