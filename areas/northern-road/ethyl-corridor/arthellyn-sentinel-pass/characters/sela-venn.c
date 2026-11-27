//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Sela Venn");
    short("Sela Venn, a pass sentry");
    description("Sela keeps the eastern lookout and updates its weather "
        "board. Her watch is for fog, falling stone, and safe passage; "
        "the well-kept signal frame is used for road conditions.");
    Gender("female");
    Race("elf");
    SetUpPersonaOfLevel("archer", 5);
}
