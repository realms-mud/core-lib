//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Mother Juno");
    short("Mother Juno, healer of the outcast camp");
    description("Juno keeps boiled water and clean cloth ready in her "
        "lean-to. She knows which families need blankets before they ask.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 1);
    addConversation(
        "/areas/linwaeth/characters/mother-junoConversation.c");
    registerEvent(load_object(
        "/areas/linwaeth/quests/winter-for-the-camp-events.c"));
}
