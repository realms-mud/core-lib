//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Lethia Var");
    short("Lethia Var, a northern vale farm worker");
    description("Lethia wears a faded green work coat and carries a "
        "bundle of twine for tying cut sheaves. Her hands are stained "
        "with soil from the garden beds, and she keeps one eye on the "
        "weather gathering over the open fields.");
    Gender("female");
    Race("elf");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/"
        "characters/lethia-varConversation.c");
}
