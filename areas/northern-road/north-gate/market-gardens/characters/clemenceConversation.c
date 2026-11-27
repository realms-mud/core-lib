//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Clemence turns a slate page "
        "toward you. @S@'I write down every turn. It is the only power "
        "I have, and it is enough when folk read it.'");
    addTopic("water dispute", "@S@'The upper plots say the Low Cut has "
        "been turned against them. House Erator's tenants say their "
        "beds are drying. Let us check the book, the stones, and the "
        "Alder Cut before blaming anyone.'");
    addTopic("water route", "@S@'The rota book is here. Mereneth tends "
        "the shared sluice; Daereth knows the Alder Cut. Ask each what "
        "they saw, then bring me the whole account.'");
    addTopic("water accepted", "@D@Clemence marks the three stops in "
        "the margin. @S@'Good. Evidence first, verdict after.'");
    addTopicEvent("water accepted", "northGateBeginWater");
    addTopic("water findings", "@S@'The road wash choked the inlet, "
        "and the stones were shifted after dark. We can post a "
        "witnessed turn for both sides, or report the night changes "
        "to the crown clerk.'");
    addTopic("shared turn", "@D@Clemence writes a new schedule and "
        "leaves room for both marks. @S@'The upper plots and Erator's "
        "tenants will each sign before the sluice is touched.'");
    addTopicEvent("shared turn", "postSharedTurn");
    addTopic("night adjustment reported", "@D@Clemence folds the "
        "account for the gate clerk. @S@'The house keeps its land and "
        "water rights. The clerk can decide what to do about the "
        "stones.'");
    addTopicEvent("night adjustment reported", "reportNightAdjustment");
    addResponse("first conversation", "Why are the lower beds drying?",
        "@D@You ask Clemence about the water dispute.");
    addResponseTopic("first conversation", "Why are the lower beds "
        "drying?", "water dispute");
    addResponse("water dispute", "Where should I look?",
        "@D@You ask for the places that can settle the account.");
    addResponseTopic("water dispute", "Where should I look?",
        "water route");
    addResponse("water route", "I will check the book, sluice, and cut.",
        "@D@You agree to investigate before choosing a remedy.");
    addResponseTopic("water route", "I will check the book, sluice, "
        "and cut.", "water accepted");
    addResponse("first conversation", "I have the full account.",
        "@D@You explain what the rota, sluice and Alder Cut show.");
    addResponsePrerequisite("first conversation",
        "I have the full account.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/north-gate/quests/"
                    "water-for-gardens.c",
                "value":"cut checked"
            ])
        ]));
    addResponseTopic("first conversation", "I have the full account.",
        "water findings");
    addResponse("water findings", "Post a crown-witnessed shared turn.",
        "@D@You recommend a rota signed by both sides.");
    addResponseTopic("water findings",
        "Post a crown-witnessed shared turn.", "shared turn");
    addResponse("water findings", "Report the night changes.",
        "@D@You ask Clemence to send the evidence to the gate clerk.");
    addResponseTopic("water findings", "Report the night changes.",
        "night adjustment reported");
}
