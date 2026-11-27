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
    player->addExperience(75);
    tell_object(player, "You gain 75 experience for settling the garden "
        "water dispute.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Water for the gardens");
    setDescription("Clemence asks for a fair account of the water shared "
        "by the upper gardens and House Erator's lower tenants.");
    addState("started", "Clemence asked me to trace the disputed garden "
        "water turn.");
    addState("turn recorded", "The rota book preserves the agreed order "
        "for the upper gardens and Erator's lower plots.");
    addState("sluice checked", "Silt and moved stones have narrowed the "
        "shared sluice.");
    addState("cut checked", "The Alder Cut is blocked by road wash, not "
        "by a broken garden gate.");
    addState("shared turn posted", "A crown-witnessed rota now protects "
        "both sides while the cut is cleared.");
    addState("night shift reported", "The gate clerk has recorded the "
        "unauthorized night changes to the sluice.");
    addTransition("started", "turn recorded", "inspectTurnBook");
    addTransition("turn recorded", "sluice checked", "inspectSluice");
    addTransition("sluice checked", "cut checked", "inspectAlderCut");
    addTransition("cut checked", "shared turn posted", "postSharedTurn");
    addTransition("cut checked", "night shift reported",
        "reportNightAdjustment");
    addFinalState("shared turn posted", "success");
    addFinalState("night shift reported", "success");
    addEntryAction("shared turn posted", "rewardWaterWork");
    addEntryAction("night shift reported", "rewardWaterWork");
    setInitialState("started");
}
