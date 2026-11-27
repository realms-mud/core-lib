//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/hadrath/quests/local-quest.c";

protected void Setup()
{
    setName("The False Tally");
    setDescription("Daerwen found fresh pens at the old muster ground. "
        "Trace the re-marked cattle and bring evidence back to Thalen.");
    addState("started", "Daerwen reported fresh pens on the old muster "
        "ground.");
    addState("count house evidence", "The Count House split tally records "
        "a disputed sale against a second Hadrath count.");
    addState("llenadur records", "The Llenadur ledger lists Hadrath-tallied "
        "cattle as sold without a matching road departure.");
    addState("pens found", "Madoc's pens hold cattle marked for a second "
        "sale.");
    addState("witness secured", "Wyn Tallis will testify about the "
        "marking irons and Madoc's orders.");
    addState("ready", "Emrys's ledger agrees with the split tallies: "
        "the herd was counted twice.");
    addTransition("started", "count house evidence",
        "recordCountHouseEvidence");
    addTransition("started", "llenadur records", "recordLlenadurEvidence");
    addTransition("started", "pens found", "inspectTallyPens");
    addTransition("count house evidence", "pens found", "inspectTallyPens");
    addTransition("llenadur records", "pens found", "inspectTallyPens");
    addTransition("pens found", "witness secured", "secureTallyWitness");
    addTransition("witness secured", "ready", "compareKeepLedger");
    addResolution("formal report", "You gave Thalen the evidence and "
        "asked him to dismiss Hester Vail, leaving the riders unpaid.",
        "dismissQuartermaster");
    addResolution("brokered restitution", "You arranged repayment to "
        "the drovers and a temporary reduction of the pasture penny.",
        "arrangeRestitution");
    setInitialState("started");
}
