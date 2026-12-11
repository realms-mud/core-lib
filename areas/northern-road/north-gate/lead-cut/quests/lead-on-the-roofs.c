//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

protected void advanceState(object player, string state)
{
    questItem::advanceState(player, state);
    player->onStateChanged(this_object(), state);
}

/////////////////////////////////////////////////////////////////////////////
public void rewardLeadReport(object player)
{
    player->addExperience(75);
    tell_object(player, "You gain 75 experience for resolving the Lead "
        "Cut report.\n");
}

/////////////////////////////////////////////////////////////////////////////
public void rewardBuyerName(object player)
{
    player->addExperience(100);
    tell_object(player, "You gain 100 experience for tracing the roof "
        "lead to its buyer.\n");
}

protected void Setup()
{
    setName("Lead on the roofs");
    setDescription("Daereth asks you to clear the Lead Cut outfall and "
        "find who is storing stripped city roof lead in the culvert.");
    addState("started", "Daereth asked me to trace the roof lead caught "
        "at the Lead Cut outfall.");
    addState("outfall cleared", "The outfall grate is packed with road "
        "silt and scraps of copper flashing.");
    addState("cache found", "The cache contains stripped roof lead and "
        "a tally from the fence's buyer.");
    addState("Edwy turned in", "I took Edwy and the roof-lead evidence "
        "to the gate guard.");
    addState("Ianto Wick named", "Edwy named Ianto Wick of Gundil as the "
        "buyer of the stolen roof lead.");
    addTransition("started", "outfall cleared", "inspectOutfall");
    addTransition("outfall cleared", "cache found", "inspectLeadCache");
    addTransition("cache found", "Edwy turned in", "turnEdwyIn");
    addTransition("cache found", "Ianto Wick named", "tradeForIanto");
    addFinalState("Edwy turned in", "success");
    addFinalState("Ianto Wick named", "success");
    addEntryAction("Edwy turned in", "rewardLeadReport");
    addEntryAction("Ianto Wick named", "rewardBuyerName");
    setInitialState("started");
}
