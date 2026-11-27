//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Gwion Hart");
    short("Gwion Hart, keeper of Hadrath's remounts");
    description("Gwion checks the paddock rails and follows every "
        "hoofprint left by the escaped stallion Ghost.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/gwionConversation.c");
}
