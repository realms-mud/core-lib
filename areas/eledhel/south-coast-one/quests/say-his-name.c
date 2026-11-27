//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

protected void advanceState(object player, string state)
{
    questItem::advanceState(player, state);
    player->onStateChanged(this_object(), state);
}

protected void Setup()
{
    setName("Say His Name");
    setDescription("Carry Hanna Lendral's request from Jory Keast's "
        "memory to Brannoc Half-Hand, then decide whether he will face "
        "Hanna at the cairn.");
    addState("started", "Hanna asked you to hear Jory Keast's memory "
        "before speaking with Brannoc.");
    addState("testimony heard", "Jory remembers seven coming from the "
        "trees, six going back, and one staying to watch the fire.");
    addState("brannoc responded", "Brannoc spoke the three names, but "
        "has not agreed to face Hanna at the cairn.");
    addState("brannoc agreed", "Brannoc agreed to face Hanna at the cairn.");
    addState("calder stood aside", "Sergeant Calder will not interfere "
        "with Hanna and Brannoc at the cairn.");
    addState("hanna's peace", "Brannoc said the three names and added "
        "a stone with Hanna.");
    addState("calder arrested Brannoc", "Calder lawfully arrested "
        "Brannoc; the camp loses its elder.");
    addState("brannoc left Linwaeth", "Brannoc refused the cairn and "
        "left Linwaeth.");
    addTransition("started", "testimony heard", "recordJoryTestimony");
    addTransition("testimony heard", "brannoc responded",
        "recordBrannocResponse");
    addTransition("brannoc responded", "brannoc agreed",
        "brannocAgreesToCairn");
    addTransition("brannoc responded", "brannoc left Linwaeth",
        "brannocLeavesLinwaeth");
    addTransition("brannoc agreed", "calder stood aside",
        "calderStandsAside");
    addTransition("brannoc agreed", "calder arrested Brannoc",
        "calderArrestsBrannoc");
    addTransition("calder stood aside", "hanna's peace",
        "recordHannaPeace");
    addFinalState("hanna's peace", "success");
    addFinalState("calder arrested Brannoc", "failure");
    addFinalState("brannoc left Linwaeth", "failure");
    setInitialState("started");
}
