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
public void rewardRavenTrust(object player)
{
    player->addExperience(25);
    tell_object(player, "Alana will remember that you helped her.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Raven Is Missing");
    setDescription("Alana Argalen has lost a small wooden raven carved "
        "for her by Halgaladh. Search the kennels and decide whether to "
        "return the chewed carving or ask for a replacement.");
    addState("started", "Alana asked me to look for her wooden raven.");
    addState("raven found", "I found the raven in Bramble's bed, chewed "
        "but still recognizable.");
    addState("returned", "I returned the chewed raven to Alana.");
    addState("recarve asked", "I asked Halgaladh to carve Alana a "
        "replacement on the road.");
    addTransition("started", "raven found", "findRaven");
    addTransition("raven found", "returned", "returnRaven");
    addTransition("raven found", "recarve asked", "askHalgaladh");
    addFinalState("returned", "success");
    addFinalState("recarve asked", "success");
    addEntryAction("returned", "rewardRavenTrust");
    addEntryAction("recarve asked", "rewardRavenTrust");
    setInitialState("started");
}
