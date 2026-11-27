//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/minlach/quests/local-quest.c";

/////////////////////////////////////////////////////////////////////////////
public void rewardLocalWork(object player)
{
    player->addExperience(100);
    tell_object(player, "You gain 100 experience for helping the Halls "
        "of Justice.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Broken Wheel");
    setDescription("Tobin asks for a fair review of a broken wheel and "
        "a disputed cargo claim.");
    addState("started", "Tobin asked me to inspect his broken cart wheel.");
    addState("wheel inspected", "The spoke failed while the hub remained "
        "intact. The wheel damage does not prove who lost the cargo.");
    addState("ready", "Halwen confirmed his maker's mark. The evidence "
        "supports a repair, but not a damages ruling.");
    addTransition("started", "wheel inspected", "inspectBrokenWheel");
    addTransition("wheel inspected", "ready", "inspectWheelwrightMark");
    addResolution("repair ordered", "Melach ordered a repair without "
        "charging Tobin damages; the cargo claim remains open.",
        "orderRepairWithoutDamages");
    addResolution("shared costs", "Melach ordered both parties to share "
        "the wheel repair cost without deciding the cargo claim.",
        "settleSharedCosts");
    setInitialState("started");
}
