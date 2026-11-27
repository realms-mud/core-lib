//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void advanceState(object player, string state)
{
    questItem::advanceState(player, state);
    player->onStateChanged(this_object(), state);
}

/////////////////////////////////////////////////////////////////////////////
public void rewardFoldBell(object player)
{
    player->addExperience(75);
    tell_object(player, "You gain 75 experience for helping Teren.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Fold Bell");
    setDescription("Teren asks me to find the missing bell from the "
        "north fold.");
    addState("started", "Teren asked me to trace the missing fold bell.");
    addState("gate checked", "The fold gate is bent but its fastening "
        "has not been cut.");
    addState("wool traced", "A strip of wool leads from the gate along "
        "the old pasture wall.");
    addState("bell found", "The bell rests beneath the stone trough "
        "at the end of the fold.");
    addState("bell returned", "Teren has put the bell back on a sound "
        "strap so the flock can be called home.");
    addTransition("started", "gate checked", "inspectGate");
    addTransition("gate checked", "wool traced", "followWool");
    addTransition("wool traced", "bell found", "findBell");
    addTransition("bell found", "bell returned", "returnBell");
    addFinalState("bell returned", "success");
    addEntryAction("bell returned", "rewardFoldBell");
    setInitialState("started");
}
