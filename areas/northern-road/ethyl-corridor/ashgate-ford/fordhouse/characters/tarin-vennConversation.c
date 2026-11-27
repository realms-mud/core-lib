//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Tarin sets down his cord and "
        "glances at the old marks on the wall. @S@'The ford stones have "
        "shifted since the last channel clearing. I need a careful "
        "account before I ask the road inspector to change the notices.'");
    addTopic("gauge briefing", "@S@'Check the pin socket in the dry "
        "chamber, then the new silt line and the slate in the water-mark "
        "alcove. The gauge may be wrong even if the ford is passable.'");
    addTopic("gauge accepted", "@D@Tarin hands you a stub of chalk. "
        "@S@'Record what the stone says. A guess could send a loaded "
        "cart into a bad crossing.'");
    addTopicEvent("gauge accepted", "ashgateBeginGauge");
    addTopic("gauge findings", "@S@'The marker slipped after the "
        "channel was cleared, and the flood line is higher than its "
        "last reading. We can reset it now, or ask Elaren to post a "
        "high-water warning until the road is remeasured.'");
    addTopic("gauge reset", "@D@Tarin sets a fresh mark beside the "
        "old pin socket. @S@'I will have the inspector verify it before "
        "the next heavy cart comes through.'");
    addTopicEvent("gauge reset", "resetGaugeMarker");
    addTopic("warning posted", "@D@Tarin writes a warning for the "
        "covered table. @S@'The ford stays open, but drivers will know "
        "to wait for a fresh measurement after high water.'");
    addTopicEvent("warning posted", "postHighWaterWarning");
    addResponse("first conversation", "Why are you checking the old marks?",
        "@D@You ask about the disturbed ford stones.");
    addResponseTopic("first conversation",
        "Why are you checking the old marks?", "gauge briefing");
    addResponse("gauge briefing", "I will inspect the gauge house.",
        "@D@You agree to compare the pin, silt, and repair slate.");
    addResponseTopic("gauge briefing", "I will inspect the gauge house.",
        "gauge accepted");
    addResponse("first conversation", "I have measured the ford.",
        "@D@You give Tarin your account of the gauge and flood line.");
    addResponsePrerequisite("first conversation",
        "I have measured the ford.", ([
            "ford gauge":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/ashgate-ford/"
                    "quests/ford-gauge.c",
                "value":"ready"
            ])
        ]));
    addResponseTopic("first conversation", "I have measured the ford.",
        "gauge findings");
    addResponse("gauge findings", "Reset the marker and request a check.",
        "@D@You ask Tarin to set the gauge against the old pin.");
    addResponseTopic("gauge findings",
        "Reset the marker and request a check.", "gauge reset");
    addResponse("gauge findings", "Post a high-water warning.",
        "@D@You recommend a warning until the road can be remeasured.");
    addResponseTopic("gauge findings", "Post a high-water warning.",
        "warning posted");
}
