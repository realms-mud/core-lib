//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ila Varden");
    short("Ila Varden, a road-warden and wheelwright");
    description("Ila keeps the repair yard's tool ledger and checks "
        "every cart before it takes the northern grade. Her work is "
        "routine maintenance for travelers, not preparation for war.");
    Gender("female");
    Race("elf");
    SetUpPersonaOfLevel("archer", 4);
}
