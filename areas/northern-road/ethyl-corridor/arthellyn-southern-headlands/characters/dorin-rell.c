//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Dorin Rell");
    short("Dorin Rell, boatwright of the northern landing");
    description("Dorin is a square-built human with tar-darkened hands "
        "and a pale scar across one knuckle. He repairs the local skiffs "
        "and teaches their owners to listen for a loose rib before a "
        "crosswind makes the fault dangerous.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("fisherman", 4);
    addTrait("/lib/instances/traits/personality/diligent.c");
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "dorin-rellConversation.c");
}
