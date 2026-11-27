//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Merrit");
    short("Merrit, the southern quay's ship chandler");
    description("Merrit checks cordage, canvas, and fittings before "
        "they leave the shelves. His hands know a sound line by touch.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("grocer", 5);
    addConversation(
        "/areas/eledhel/southern-city/characters/"
        "merritConversation.c");
}
