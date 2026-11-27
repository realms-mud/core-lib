//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Cadoc Penn");
    short("Cadoc Penn, keeper of the tide bell");
    description("Cadoc reads the creek by its wind-lines and the worn "
        "marks on his tide board. He keeps his late wife's tide table "
        "wrapped in waxed cloth.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("fisherman", 3);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/cadoc-pennConversation.c");
}
