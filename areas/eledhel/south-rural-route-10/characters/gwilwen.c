//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Gwilwen");
    short("Gwilwen, a drover on the Llenadur road");
    description("Gwilwen watches the shared pasture gates and keeps a "
        "small tally of the flocks that use the road.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/eledhel/south-rural-route-10/characters/"
        "gwilwenConversation.c");
}
