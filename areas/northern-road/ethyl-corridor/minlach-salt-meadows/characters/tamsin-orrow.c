//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Tamsin Orrow");
    short("Tamsin Orrow, a northbound peddler");
    description("Tamsin keeps her road letters in a waxed leather "
        "packet and her price list in a separate book. Her patient "
        "pack mule waits beside the Salt House wall.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("grocer", 3);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/tamsin-orrowConversation.c");
}
