//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Ama");
    short("Ama, cook at the Common Measure");
    description("Ama tends the Common Measure's kitchen, turning "
        "mill flour into dawn loaves for the west-gate watch. She "
        "keeps one loaf aside for anyone who arrives hungry.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 3);
    addConversation("/areas/eledhel/central-rural/characters/"
        "ama/startingConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/central-rural/quests/resident-events.c"));
}
