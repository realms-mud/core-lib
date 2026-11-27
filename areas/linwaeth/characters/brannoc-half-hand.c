//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Brannoc Half-Hand");
    short("Brannoc Half-Hand, elder of the outcast camp");
    description("Brannoc keeps the camp's fire and stores in order. "
        "Two missing fingers remind him of the caravan fight he led "
        "as a boy.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/linwaeth/characters/brannoc-half-handConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/south-coast-one/quests/"
        "say-his-name-events.c"));
    registerEvent(load_object(
        "/areas/linwaeth/quests/winter-for-the-camp-events.c"));
}
