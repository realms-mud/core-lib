//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Nael Oren");
    short("Nael Oren, fisher of the sheltered bay");
    description("Nael is a lean human man with salt-white hair and "
        "carefully mended sleeves. He sorts each catch by size, saving "
        "the small fish for bait and the best of the larger ones for "
        "the settlement's smokehouse.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("fisherman", 3);
    addTrait("/lib/instances/traits/personality/patient.c");
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "nael-orenConversation.c");
}
