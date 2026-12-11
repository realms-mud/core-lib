//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/minlach/quests/local-quest.c";

/////////////////////////////////////////////////////////////////////////////
public void rewardLocalWork(object player)
{
    player->addExperience(50);
    tell_object(player, "Caelwen records the unusual morning mark. "
        "The reading is filed without an explanation.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Cistern's Morning Measure");
    setDescription("Sister Caelwen asks for a careful reading of the "
        "church's licensed cistern gauge.");
    addState("started", "Caelwen asked me to compare the cistern gauge "
        "with the draw slate.");
    addState("ready", "The gauge sits below the last recorded "
        "draw. The difference is real, but its cause is unknown.");
    addResolution("reading filed", "I filed the first unusual cistern "
        "reading with Caelwen. No cause has been established.",
        "fileCisternMeasure");
    addTransition("started", "ready", "inspectCisternGauge");
    setInitialState("started");
}
