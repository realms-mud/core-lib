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
public void rewardThoroughRepair(object player)
{
    player->addExperience(150);
    tell_object(player, "Corven records the careful repair and shows you "
        "how to read his brass lift gauge.\n");
}

/////////////////////////////////////////////////////////////////////////////
public void rewardTemporaryRepair(object player)
{
    player->addExperience(75);
    tell_object(player, "The lift moves again, though Corven warns that "
        "the pin will need another inspection before the season turns.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Lift's Last Pin");
    setDescription("Corven asked me to find why the Arthellyn lift has "
        "begun to settle unevenly.");
    addState("started", "Corven has asked me to inspect the lift.");
    addState("weight checked", "The counterweight is settling below its "
        "ledger mark.");
    addState("rail checked", "Fine grit has gathered along the guide rail.");
    addState("source checked", "A brown silt seam below the falls matches "
        "the grit on the rail.");
    addState("ready", "Corven can fit a replacement pin and clear the rail.");
    addState("lift repaired", "The new pin is fitted and the guide rail "
        "has been cleared.");
    addState("temporary repair", "The lift has a new pin, but the grit "
        "remains in its guide rail.");
    addTransition("started", "weight checked", "checkCounterweight");
    addTransition("weight checked", "rail checked", "checkGuideRail");
    addTransition("rail checked", "source checked", "checkSiltSeam");
    addTransition("source checked", "ready", "prepareRepair");
    addTransition("ready", "lift repaired", "flushAndReplace");
    addTransition("ready", "temporary repair", "replacePinOnly");
    addFinalState("lift repaired", "success");
    addFinalState("temporary repair", "success");
    addEntryAction("lift repaired", "rewardThoroughRepair");
    addEntryAction("temporary repair", "rewardTemporaryRepair");
    setInitialState("started");
}
