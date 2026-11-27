//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Joss Varrow");
    short("Joss Varrow, a wildfowler with a punt");
    description("Joss checks a short line of nets beside his punt. "
        "He blames the fox for the torn mesh, though the twine is "
        "frayed where it rubs against the boat.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("forester", 3);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/joss-varrowConversation.c");
}
