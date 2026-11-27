//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Halen Vire");
    short("Halen Vire, a local mountain guide");
    description("Halen wears a grey wool cloak patched at both elbows. "
        "A walking staff, a small weather glass, and a folded route "
        "chart hang from his pack. He watches the cloud line rather "
        "than the passing travelers.");
    Gender("male");
    Race("elf");
    SetUpPersonaOfLevel("ranger", 5);
    addConversation("/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/"
        "characters/halen-vireConversation.c");
}
