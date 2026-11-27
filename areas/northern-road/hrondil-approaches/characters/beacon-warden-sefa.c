//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Sefa Lund");
    short("Sefa Lund, keeper of the Tor Beacon");
    description("Sefa is an elderly Hrondil pensioner in a weathered "
        "wool cloak. She keeps the old beacon platform swept, though "
        "its mirror bracket has not held a signal in a generation. "
        "Her eyes still follow the northern ridge whenever fog lifts.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/northern-road/hrondil-approaches/characters/"
        "beacon-warden-sefaConversation.c");
    registerEvent(load_object(
        "/areas/northern-road/hrondil-approaches/quests/"
        "tor-beacon-events.c"));
}
