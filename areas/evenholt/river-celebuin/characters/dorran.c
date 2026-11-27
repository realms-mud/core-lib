//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Dorran");
    short("Dorran, a river fisher");
    description("Dorran tends a small gravel-bar camp and checks his "
        "weir baskets between casts. His knees ache in cold water, but "
        "he will not leave the river while his granddaughter still "
        "thinks its rocks need settling.");

    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("fisherman", 5);
    addConversation("/areas/evenholt/river-celebuin/characters/"
        "conversations/dorran.c");
}
