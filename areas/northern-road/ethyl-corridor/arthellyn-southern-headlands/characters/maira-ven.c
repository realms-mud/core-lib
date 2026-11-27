//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Maira Ven");
    short("Maira Ven, headland watch");
    description("Maira is a broad-shouldered human woman with close-cropped "
        "black hair and a faded blue watch coat. She keeps the signal "
        "lantern shuttered in clear weather and checks every reef mark "
        "after a hard swell.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("city guard", 4);
    addTrait("/lib/instances/traits/personality/diligent.c");
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "maira-venConversation.c");
}
