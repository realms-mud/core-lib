//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Mellath");
    short("Mellath, a drover bound for the wool market");
    description("Mellath walks beside an empty cart and watches the road "
        "for loose hurdles and strayed sheep.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/south-rural-route-11/characters/"
        "mellathConversation.c");
}
