//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Merron");
    short("Merron, a hill-country crofter");
    description("Merron Tallis tends a small upland croft beneath the "
        "limestone ridge. His well fails each summer when the stream "
        "vanishes into a swallow hole, and he trades oat sacks for "
        "news with passing carters.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("swordsman", 2);
}
