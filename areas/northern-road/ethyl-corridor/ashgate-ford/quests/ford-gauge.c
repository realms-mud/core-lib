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
public void rewardFordWork(object player)
{
    player->addExperience(100);
    tell_object(player, "You gain 100 experience for helping at "
        "Ashgate Ford.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void addResolution(string state, string description, string event)
{
    addState(state, description);
    addTransition("ready", state, event);
    addFinalState(state, "success");
    addEntryAction(state, "rewardFordWork");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Ford's True Measure");
    setDescription("Tarin asks for a careful reading of the old ford "
        "gauge after the channel was cleared and the crossing stones "
        "shifted.");
    addState("started", "Tarin asked me to inspect the Ashgate Ford gauge.");
    addState("pin checked", "The gauge marker has slipped in its worn "
        "socket.");
    addState("silt checked", "Fresh silt and gravel show that high water "
        "has altered the edge of the crossing.");
    addState("ready", "The repair slate shows the marker was not checked "
        "after the channel was cleared two winters ago.");
    addTransition("started", "pin checked", "inspectOldGauge");
    addTransition("pin checked", "silt checked", "inspectSiltLine");
    addTransition("silt checked", "ready", "readRepairSlate");
    addResolution("marker reset", "Tarin reset the marker and will have "
        "the road inspector verify its height.",
        "resetGaugeMarker");
    addResolution("warning posted", "Tarin posted a high-water warning "
        "while the ford is remeasured.", "postHighWaterWarning");
    setInitialState("started");
}
