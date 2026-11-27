//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Mother Tegan");
    short("Mother Tegan, keeper of the west-tower shrine");
    description("Mother Tegan tends the names of Hadrath's riders "
        "lost in the last orc war and keeps the shrine clean.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("priest", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/teganConversation.c");
}
