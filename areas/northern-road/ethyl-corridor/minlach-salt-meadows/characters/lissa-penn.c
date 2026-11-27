//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Lissa Penn");
    short("Lissa Penn, Cadoc's granddaughter");
    description("Lissa gathers samphire above the mud and keeps a "
        "piece of fish beside the dike for the fox she calls Ragtail.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 1);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/lissa-pennConversation.c");
}
