//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Sir Edmar Hollin");
    short("Sir Edmar Hollin, knight-warden of the Werric precinct");
    description("Edmar keeps the chapter house steady while its senior "
        "knights are called away to the capital.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("werric knight", 8);
    addConversation(
        "/areas/linwaeth/characters/sir-edmar-hollinConversation.c");
}
