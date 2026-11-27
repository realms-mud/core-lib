//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ferrin Ash");
    short("Ferrin Ash, the Bowl's farrier and wheelwright");
    description("Ferrin keeps a small forge beside the wagon ground. "
        "A length of dark iron from the north pass rests on his anvil, "
        "saved for road fittings that cannot fail at a bend.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 5);
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/ferrin-ashConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin-events.c"));
}
