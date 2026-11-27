//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Tovan Reth");
    short("Tovan Reth, the foothill guide");
    description("Tovan is a broad-shouldered trail guide with a staff "
        "marked in handspans. He checks the creek gauges each morning "
        "and keeps a careful record of snowmelt on the pass.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("archer", 5);
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/characters/"
        "tovan-rethConversation.c");
}
