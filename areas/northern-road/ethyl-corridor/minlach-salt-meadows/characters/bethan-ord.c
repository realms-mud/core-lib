//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Bethan Ord");
    short("Bethan Ord, shepherd of the saltings flock");
    description("Bethan watches the sheep from a hummock above the "
        "creeks. She knows which ewes turn back at the tide and which "
        "lambs will follow any open gate.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/bethan-ordConversation.c");
}
