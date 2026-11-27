//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Every blade has a flaw. Hold it "
        "still and it will tell you where.'");
    addTopic("grain and knot briefing", "@S@'The ironwood practice "
        "swords are splitting along the grain. Bring blanks from the "
        "armory; Davy can turn them, and Johan can set their weight.'");
    addTopic("grain and knot accepted", "@D@You agree to help make "
        "practice swords that teach patience instead of bad habits.");
    addTopicEvent("grain and knot accepted", "beginGrainAndKnot");
    addTopic("test the swords", "@D@You ask Corin to test the new "
        "practice swords.");
    addTopicEvent("test the swords", "testPracticeSwords");
    addTopic("recommend davy", "@D@You ask Corin to let Davy try as "
        "a squire candidate.");
    addTopicEvent("recommend davy", "recommendDavy");
    addTopic("commission davy", "@D@You ask Corin to send Davy home "
        "with a commission for Sion Turner.");
    addTopicEvent("commission davy", "commissionDavyHome");
    addResponse("first conversation", "Can I help with the practice swords?",
        "@S@'If you can keep a straight edge and an open mind, yes.'");
    addResponseTopic("first conversation",
        "Can I help with the practice swords?", "grain and knot briefing");
    addResponse("grain and knot briefing", "I will help.",
        "@D@You accept Corin's request.");
    addResponseTopic("grain and knot briefing", "I will help.",
        "grain and knot accepted");
}
