//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Garrow");
    short("Garrow Millward, keeper of the brook mill");
    description("Garrow listens to the mill wheel and watches the "
        "flour sacks more closely than the keep's accounts.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("miller", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/garrowConversation.c");
}
