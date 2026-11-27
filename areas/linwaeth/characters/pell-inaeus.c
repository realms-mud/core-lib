//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Pell Inaeus");
    short("Pell Inaeus, a carter on Kell's coast road");
    description("Pell checks his harness before he checks the cargo, "
        "and does not like how often the loads change after dark.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 4);
    addConversation("/areas/linwaeth/characters/pell-inaeusConversation.c");
}
