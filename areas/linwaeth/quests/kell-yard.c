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
    setName("Kell's Yard");
    setDescription("Record what the cart yard's public tally shows "
        "before pursuing the unexplained night movements.");
    addState("started", "Petra has agreed to discuss the unexplained "
        "night marks in the public yard tally.");
    addState("tally recorded", "The public book records dates but no "
        "destinations or cargo descriptions.");
    addState("awaiting regional evidence", "Corroboration from the "
        "coast, Rhuendhen, and Region E is needed before Petra risks "
        "sharing her second ledger or the false floor is opened.");
    addTransition("started", "tally recorded", "inspectYardTally");
    addTransition("tally recorded", "awaiting regional evidence",
        "confirmLocalEvidence");
    setInitialState("started");
}
