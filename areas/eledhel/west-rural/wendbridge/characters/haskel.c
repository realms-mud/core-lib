//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Haskel");
    short("Haskel, the road warden's deputy");
    description("Haskel takes the night watch and is embarrassed that he "
        "sometimes sleeps through it. His blanket is already folded on the "
        "travellers' bunk. He says, \"I was resting my eyes. In a guarding "
        "way.\"");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("city guard", 2);
}
