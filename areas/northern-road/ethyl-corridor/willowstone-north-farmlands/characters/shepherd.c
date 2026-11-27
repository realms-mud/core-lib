//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Teren");
    short("Teren, keeper of the north fold");
    description("Teren checks the gate ropes and the flock's water "
        "before the road traffic begins. A clean bell cord hangs "
        "from her belt.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/"
        "characters/shepherdConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/"
        "quests/resident-events.c"));
}
