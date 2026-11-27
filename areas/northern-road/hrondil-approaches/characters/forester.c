//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Iarwen");
    short("Iarwen, a northern forester");
    description("Iarwen marks safe paths along the ridge and watches "
        "the Tor Gap. She would rather move a wolf den than kill a "
        "pair that keeps the croft rats down.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("archer", 3);
}
