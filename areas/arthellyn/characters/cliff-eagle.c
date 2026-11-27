//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("eagle");
    short("a cliff eagle");
    description("A broad-winged eagle keeps to the bare granite above "
        "the road. It watches the coast from a high perch, then lifts "
        "on the wind when travelers approach.");
    SetUpPersonaOfLevel("eagle", 3);
}
