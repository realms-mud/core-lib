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
public void rewardRollWork(object player)
{
    player->addExperience(100);
    tell_object(player, "You gain 100 experience for resolving the "
        "Wall Roll appeal.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void addResolution(string state, string description, string event)
{
    addState(state, description);
    addTransition("ready", state, event);
    addFinalState(state, "success");
    addEntryAction(state, "rewardRollWork");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Struck from the Roll");
    setDescription("Widow Tessaly asks for help proving that her "
        "removal from the Wall Roll was a clerical error.");
    addState("started", "Tessaly asked me to check the Wall Roll entry.");
    addState("page checked", "The public Roll entry is dated incorrectly.");
    addState("copy slip found", "A copying slip connects Arlo to the "
        "incorrect date.");
    addState("proof found", "Caranor recovered Tessaly's marriage letter "
        "from the dead-letter box.");
    addState("ready", "The Roll, copying slip, marriage letter, and house "
        "claim support Tessaly's appeal.");
    addTransition("started", "page checked", "readRollPage");
    addTransition("page checked", "copy slip found", "findCopyingSlip");
    addTransition("copy slip found", "proof found", "recoverMarriageLetter");
    addTransition("proof found", "ready", "checkClaimNotice");
    addResolution("restored", "Haldis restored Tessaly to the Wall Roll.",
        "restoreWallRollPlace");
    addResolution("fair sale", "Haldis arranged a fair sale of Tessaly's "
        "house beyond the wall.", "arrangeFairHouseSale");
    addResolution("claim exposed", "Haldis rejected the neighbor's claim "
        "and recorded the attempted abuse.", "exposeHouseClaim");
    setInitialState("started");
}
