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
public void rewardTorBeacon(object player)
{
    player->addExperience(50);
    tell_object(player, "You gain 50 experience for recording the old "
        "beacon's condition.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Tor Beacon");
    setDescription("Sefa Lund asks me to inspect the old beacon "
        "platform and report what remains of its mirror.");
    addState("started", "Sefa asked me to inspect the Tor Beacon's "
        "mirror bracket and sightline.");
    addState("beacon checked", "The mirror bracket is rusted and its "
        "socket is empty. The platform and cistern remain in place.");
    addState("finding recorded", "I gave Basil an accurate account of "
        "the old beacon's condition.");
    addState("beacon lit", "I lit the old beacon once for Sefa. No "
        "signal answered from the north.");
    addTransition("started", "beacon checked", "inspectBeacon");
    addTransition("beacon checked", "finding recorded",
        "recordBeaconForBasil");
    addTransition("beacon checked", "beacon lit", "lightBeaconForSefa");
    addFinalState("finding recorded", "success");
    addFinalState("beacon lit", "success");
    addEntryAction("finding recorded", "rewardTorBeacon");
    addEntryAction("beacon lit", "rewardTorBeacon");
    setInitialState("started");
}
