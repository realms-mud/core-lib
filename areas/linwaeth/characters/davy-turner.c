//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Davy Turner");
    short("Davy Turner, stable boy at the Werric precinct");
    description("Davy's hands are callused from the stable, but his "
        "pockets hold a wood-turner's pencil and a folded list of cuts.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation("/areas/linwaeth/characters/davy-turnerConversation.c");
    registerEvent(
        load_object("/areas/linwaeth/quests/grain-and-knot-events.c"));
}
