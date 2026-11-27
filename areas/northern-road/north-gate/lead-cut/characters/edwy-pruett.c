//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Edwy Pruett");
    short("Edwy Pruett, a fence in the culvert");
    description("Edwy keeps a dry nook behind the old drain stones. "
        "He buys stripped roof lead and sells small metal goods north.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("rogue", 2);
    addConversation("/areas/northern-road/north-gate/lead-cut/characters/"
        "edwy-pruettConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/north-gate/lead-cut/quests/"
        "resident-events.c"));
}
