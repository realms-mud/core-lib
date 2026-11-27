//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Pike");
    short("Pike, a sentry at Vargath's toll bar");
    description("Pike watches the cart road from behind the toll bar. "
        "His bored manner does little to hide his worry about the "
        "captain who keeps the workers' count.");

    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("axeman", 8);
    addConversation("/areas/eledhel/vargath-keep/approach/"
        "characters/conversations/pike.c");
}
