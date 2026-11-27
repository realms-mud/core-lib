//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Emrys Penn");
    short("Emrys Penn, Hadrath's record-keeper");
    description("Emrys compares the keep ledgers with the count-reeve's "
        "split sticks and checks each entry twice.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/emrysConversation.c");
    registerEvent(
        load_object("/areas/eledhel/hadrath/quests/resident-events.c"));
}
