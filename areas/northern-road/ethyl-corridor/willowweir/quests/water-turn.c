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
public void rewardWaterWork(object player)
{
    player->addExperience(100);
    tell_object(player, "You gain 100 experience for helping Willowweir.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("A Turn at Willowweir");
    setDescription("Naven asks for a fair account of the water supply "
        "after the lower crofts begin to dry.");
    addState("started", "Naven asked me to trace the failing water turn.");
    addState("weir checked", "The weir board still shows the agreed order "
        "for the crofts and orchard.");
    addState("bank checked", "The lower ditch has lost water through a "
        "washed section of bank.");
    addState("ready", "The press ledger confirms the orchard outlet was "
        "closed after the last pressing; nobody diverted the croft water.");
    addState("ditch repaired", "Naven and the orchard keeper arranged a "
        "shared work crew to repair the bank.");
    addState("water rotation", "Naven and the orchard keeper posted a "
        "temporary shared water rotation.");
    addTransition("started", "weir checked", "inspectWeirSetting");
    addTransition("weir checked", "bank checked", "inspectDitchBank");
    addTransition("bank checked", "ready", "readPressLedger");
    addTransition("ready", "ditch repaired", "repairCommonDitch");
    addTransition("ready", "water rotation", "setWaterRotation");
    addFinalState("ditch repaired", "success");
    addFinalState("water rotation", "success");
    addEntryAction("ditch repaired", "rewardWaterWork");
    addEntryAction("water rotation", "rewardWaterWork");
    setInitialState("started");
}
