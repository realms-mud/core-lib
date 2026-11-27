//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/local-quest.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Iron That Coughs");
    setDescription("Bennic's cheap bar iron has failed in the field. "
        "Trace its source before a second tool or a person is hurt.");
    addState("started", "Bennic asked me to trace the bar iron that "
        "snapped Ollo's ploughshare.");
    addState("share inspected", "The broken share has no assay stamp. "
        "A three-pronged crowfoot has been nicked into its tang.");
    addState("pin compared", "Torven's cracked mill pin carries the same "
        "grain and the same rough crowfoot cut.");
    addState("slate read", "Rethan's slate shows an unconfirmed cart "
        "after dark; it is a lead, not proof of a crime.");
    addState("board read", "The cellar tally board repeats the crowfoot "
        "and marks several night loads.");
    addState("cache found", "Unassayed bars lie behind a recently built "
        "false wall. Fresh wheel ruts end at the stair.");
    addState("ready", "The cellar, mill pin, and share connect the "
        "cheap iron to a night cart. Jory can be confronted without "
        "guessing at his handler's role.");
    addTransition("started", "share inspected", "inspectBrokenShare");
    addTransition("share inspected", "pin compared", "compareMillPin");
    addTransition("pin compared", "slate read", "readRoadSlate");
    addTransition("slate read", "board read", "readTallyBoard");
    addTransition("board read", "cache found", "findIronCache");
    addTransition("cache found", "ready", "confirmCacheRuts");
    addResolution("report carriers", "I gave the confirmed cellar and "
        "cart evidence to the west-gate watch. Jory was detained for "
        "his debt, and the cache was sealed without exposing his family.",
        "reportIronCarriers");
    addResolution("help Jory", "I helped Jory name the Back Lane drop "
        "and arranged to clear his cart debt. He will tell the watch "
        "what he knows without being treated as the whole network.",
        "helpJory");
    addResolution("keep the iron", "I bought the bars for Bennic at a "
        "loss. The immediate danger is gone, but the crowfoot trail "
        "ends here and the source remains unknown.",
        "keepIron");
    setInitialState("started");
}
