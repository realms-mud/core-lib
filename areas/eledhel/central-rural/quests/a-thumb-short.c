//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/local-quest.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("A Thumb Short");
    setDescription("Nessa and Torven's tallies disagree. Compare the "
        "measures before accusing either household of shorting the "
        "common stores.");
    addState("started", "Nessa asked me to compare the granary and mill "
        "accounts before Measure Day.");
    addState("ledgers compared", "Both ledgers agree on the number of "
        "sacks; the recorded weights differ by a thumb per sack.");
    addState("standard tested", "The Common Measure's iron bushel "
        "holds the correct amount, ruling out the shared standard.");
    addState("ready", "Torven's newer wooden measure has a damp-swollen "
        "rim band made from Bennic's unassayed iron. The missing grain "
        "is a faulty measure, not "
        "fraud by Nessa or Torven. The finding can be announced or "
        "settled quietly.");
    addTransition("started", "ledgers compared", "compareLedgers");
    addTransition("ledgers compared", "standard tested", "testCommonMeasure");
    addTransition("standard tested", "ready", "traceRimBand");
    addResolution("public measure", "At Measure Day I explained the "
        "fault in the rim band and asked every household to check its "
        "tools. Bennic accepted the shame of the bad iron; nobody was "
        "accused of stealing grain.",
        "announceMeasureShort");
    addResolution("quiet repair", "Nessa and Torven replaced the rim "
        "band before the next tally. The stores were corrected without "
        "turning a repair into a public accusation.",
        "settleMeasureQuietly");
    setInitialState("started");
}
