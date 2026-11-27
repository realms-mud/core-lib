//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Meric");
    short("Master Meric, a buyer's agent in a grey coat");
    description("Meric watches the room with a trained soldier's "
        "attention. A small signet shows a man on horseback beneath "
        "storm clouds.");

    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("swordsman", 20);
    addConversation("/areas/eledhel/vargath-keep/characters/"
        "conversations/meric.c");
}
