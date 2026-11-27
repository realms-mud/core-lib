//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/minlach/quests/local-quest.c";

/////////////////////////////////////////////////////////////////////////////
public void rewardLocalWork(object player)
{
    player->addExperience(100);
    tell_object(player, "You gain 100 experience for helping the "
        "Drainwardens.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Rain in the Physic Garden");
    setDescription("Mother Ottilie asks for evidence before the "
        "Drainwardens change a garden runoff channel.");
    addState("started", "Ottilie asked me to compare the flood tallies "
        "with the garden runoff.");
    addState("tally checked", "The dated wall tallies show the diversion "
        "predates the latest complaints.");
    addState("ready", "The dye sump confirms a plank diverts the flow. "
        "Either reopening the old channel or fitting a shared sluice "
        "would address the cause.");
    addTransition("started", "tally checked", "inspectTallyWall");
    addTransition("tally checked", "ready", "inspectDyeSump");
    addResolution("dam broken", "The plank is removed and the old "
        "channel is reopened. The garden is asked to monitor the level.",
        "breakTheDam");
    addResolution("shared sluice", "A fitted sluice shares the water "
        "between the garden and the lower channel.",
        "fitSharedSluice");
    setInitialState("started");
}
