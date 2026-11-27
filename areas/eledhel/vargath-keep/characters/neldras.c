//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Neldras");
    short("Neldras, a foreman at the ironworks");
    description("Neldras keeps a careful tally of the workers and "
        "their hours. He and Vargath share a surname, though he "
        "does not volunteer what else they share.");

    Gender("male");
    Race("human");
    addConversation("/areas/eledhel/vargath-keep/characters/"
        "conversations/neldras.c");
}
