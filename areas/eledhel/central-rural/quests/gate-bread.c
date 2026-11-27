//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/local-quest.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Gate Bread");
    setDescription("Carry Ama's dawn loaves to the west-gate watch, "
        "and decide whether to stop when Pera's cart breaks down.");
    addState("started", "Ama gave me four loaves for the west-gate "
        "watch before the morning bell.");
    addState("ready", "Pera's cart has lost a wheel beside "
        "the stand. Her apples are rolling into the coach road.");
    addTransition("started", "ready", "findCartTrouble");
    addResolution("help Pera", "I stopped to help Pera reset her "
        "cart wheel. The watch received the loaves late and cool, "
        "but Pera saved the rest of her load.",
        "helpPera");
    addResolution("hurry to gate", "I carried the loaves straight "
        "to the gate before the bell. Pera lost half her apples "
        "beneath passing wheels.",
        "hurryToGate");
    setInitialState("started");
}
