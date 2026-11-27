//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Weeping Figurehead");
    setDescription("Learn why the museum's harbor figurehead appears "
        "to weep, then decide whether to repair the skylight or preserve "
        "the attraction.");
    addState("started", "Grubb asked me to watch the museum's figurehead "
        "through a storm.");
    addState("storm watched", "After a storm, the figurehead's painted "
        "face was wet.");
    addState("cause found", "Salt spray came through a cracked skylight "
        "above the figurehead. The marks have a mundane cause.");
    addState("skylight repaired", "Aubret, the southern-city glassblower, "
        "cut a pane for the cracked skylight. The figurehead is protected "
        "and its label explains the old tale.");
    addState("attraction preserved", "Osric left the cracked skylight "
        "unrepaired because visitors come to see the weeping maid.");
    addTransition("started", "storm watched", "watchThroughStorm");
    addTransition("storm watched", "cause found", "inspectSkylight");
    addTransition("cause found", "skylight repaired", "repairSkylight");
    addTransition("cause found", "attraction preserved",
        "preserveFigurehead");
    addFinalState("skylight repaired", "success");
    addFinalState("attraction preserved", "success");
    setInitialState("started");
}
