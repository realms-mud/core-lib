//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Edrin");
    short("Edrin, an Aegis harbor sentry");
    description("Edrin keeps the harbor wicket clear for supply carts "
        "and checks each passage against the receiving slate.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("city guard", 6);
    addConversation(
        "/areas/ethyl-tirath/city/characters/harbor-sentryConversation.c");
}
