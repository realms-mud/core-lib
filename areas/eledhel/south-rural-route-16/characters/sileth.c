//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Sileth");
    short("Sileth, a keeper of the roadside shrine");
    description("Sileth lives at a nearby croft and sweeps the shrine "
        "threshold when she brings water to the spring. She keeps the "
        "offerings in view and never claims the old stones have powers.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
}
