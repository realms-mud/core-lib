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
public void rewardSignalSurvey(object player)
{
    player->addExperience(100);
    tell_object(player, "You gain 100 experience for helping keep the "
        "Arthellyn road legible.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("A Flag Above the Bend");
    setDescription("Mairen Thal asks me to trace a damaged signal "
        "station above the Arthellyn granite bends.");
    addState("started", "Mairen asked me to inspect the road signal.");
    addState("code checked", "The slate still gives the correct "
        "House Arthellyn signal code.");
    addState("approach checked", "A granite wall hides the lower "
        "staff from the wagon turn.");
    addState("ready", "The upper staff ring is sound, but the lower "
        "retaining pin is split.");
    addState("signal raised", "The open-road flag has been moved to "
        "the visible upper ring.");
    addState("traffic held", "Mairen has kept the warning signal up "
        "until the lower staff is repaired.");
    addTransition("started", "code checked", "checkSignalCode");
    addTransition("code checked", "approach checked",
        "checkBlindApproach");
    addTransition("approach checked", "ready", "checkUpperPin");
    addTransition("ready", "signal raised", "raiseUpperSignal");
    addTransition("ready", "traffic held", "holdTraffic");
    addFinalState("signal raised", "success");
    addFinalState("traffic held", "success");
    addEntryAction("signal raised", "rewardSignalSurvey");
    addEntryAction("traffic held", "rewardSignalSurvey");
    setInitialState("started");
}
