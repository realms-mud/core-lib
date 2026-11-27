//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Taren");
    short("Taren, a retired sailor on a bench");
    description("Taren's salt-and-pepper hair is wind-tossed, and blue "
        "eyes watch the harbor. He is stoic and kind.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("fisherman", 4);
    addTrait("/lib/instances/traits/eyes/blue.c");
    addTrait("/lib/instances/traits/hair/salt-and-pepper.c");
    addTrait("/lib/instances/traits/personality/stoic.c");
    addTrait("/lib/instances/traits/personality/kind.c");
    addConversation(
        "/areas/eledhel/southern-city/characters/streets/"
        "tarenConversation.c");
}
