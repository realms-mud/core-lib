//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ebba Lark");
    short("Sergeant Ebba Lark, crown salt-tally officer");
    description("Ebba keeps her tally book wrapped in oilcloth and "
        "counts each boiling-house chimney at dusk. She respects "
        "Wenna Hask's work but cannot make the crown's numbers agree.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("city guard", 5);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/ebba-larkConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/quests/"
        "resident-events.c"));
}
