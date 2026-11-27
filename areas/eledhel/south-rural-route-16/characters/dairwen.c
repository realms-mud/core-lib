//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Dairwen");
    short("Dairwen, a crofter tending the grain strips");
    description("Dairwen works a small holding near Oelthir. She checks "
        "the field drain after rain and leaves the common grain strips "
        "for travelers to glean once the tenant crop is gathered.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
}
