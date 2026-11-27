//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ysolde Carrow");
    short("Ysolde Carrow, crown road warden");
    description("Ysolde keeps the Wendbridge toll book and writes to "
        "Sergeant Maine when the count falls short. She says, \"The road's "
        "free. The bridge isn't. Everybody wants the bridge and not the "
        "fee.\"");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("city guard", 3);
}
