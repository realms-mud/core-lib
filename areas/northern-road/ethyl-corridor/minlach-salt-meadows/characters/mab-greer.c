//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Mab Greer");
    short("Mab Greer, keeper of the Salt House");
    description("Mab runs a small alehouse from a retired boiling shed. "
        "She has set a pail beneath the leak in the thatch and insists "
        "the drip is part of the room price.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 3);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/mab-greerConversation.c");
}
