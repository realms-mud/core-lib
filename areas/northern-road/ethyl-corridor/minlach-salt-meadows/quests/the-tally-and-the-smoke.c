//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Tally and the Smoke");
    setDescription("Ebba Lark asked me to compare Halidhen's salt tally "
        "with the smoke from its boiling houses.");
    addState("started", "Ebba asked me to count the boiling-house "
        "chimneys and follow the cart ruts to the sea dike.");
    addState("evidence found", "The Gull Cellar holds salt sacks marked "
        "with forged Belathon cargo seals.");
    addState("reported", "The forged cargo seals have been reported.");
    addState("warned Wenna", "Wenna has been warned about the forged "
        "cargo seals.");
    addState("carrying seal north", "A forged cargo seal is being carried "
        "north as evidence.");
    addFinalState("reported", "success");
    addFinalState("warned Wenna", "success");
    addFinalState("carrying seal north", "success");
    addTransition("started", "evidence found", "recordLowRoadSeals");
    addTransition("evidence found", "reported", "reportLowRoadSeals");
    addTransition("evidence found", "warned Wenna", "warnWennaHask");
    addTransition("evidence found", "carrying seal north",
        "carryLowRoadSealNorth");
    setInitialState("started");
}
