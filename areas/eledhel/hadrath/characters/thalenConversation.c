//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/eledhel/hadrath/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Captain Thalen studies the "
        "patrol board before he answers. @S@'A quiet road is a safe "
        "road. I would like to know why the numbers disagree.'");
    addTopic("the tallies", "@S@'Daerwen has found fresh pens at the "
        "old muster ground. Ask her what she saw, then bring the "
        "evidence to my record room.'");
    addTopic("tally resolution", "@D@Thalen compares the books and "
        "the testimony. @S@'The marks are clear. What do you recommend?'");
    addTopic("formal report", "@S@'I will dismiss Hester and file the "
        "evidence. The riders will be owed their wages, but the silver "
        "is not here yet.'");
    addTopicEvent("formal report", "dismissQuartermaster");
    addTopic("broker restitution", "@S@'I will seek repayment from "
        "Pryce, clear Kit's name, and halve the pasture penny for a year.'");
    addTopicEvent("broker restitution", "arrangeRestitution");
    addResponse("first conversation", "What do the riders need?",
        "@S@'Their wages, on time. I have asked the steward for the "
        "silver again.'");
    addResponseTopic("first conversation", "What do the riders need?",
        "the tallies");
    addResponse("the tallies", "Who keeps the records?",
        "@S@'Emrys Penn. He trusts the ink more than he trusts me.'");
    addResponse("the tallies", "I have the evidence for you.",
        "@D@You lay out the tally sticks, the witness, and the ledger.");
    gateQuestResponse("the tallies", "I have the evidence for you.",
        "false-tally", "ready");
    addResponseTopic("the tallies", "I have the evidence for you.",
        "tally resolution");
    addResponse("tally resolution", "File a formal report.",
        "@D@You recommend dismissing Hester and recording the evidence.");
    addResponseTopic("tally resolution", "File a formal report.",
        "formal report");
    addResponse("tally resolution", "Broker repayment and restitution.",
        "@D@You recommend repaying the drovers and reducing the fee.");
    addResponseTopic("tally resolution",
        "Broker repayment and restitution.", "broker restitution");
}
