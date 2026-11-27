//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/eledhel/hadrath/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Daerwen glances toward the "
        "wood edge. @S@'Nobody has used that camp since my father rode "
        "north. Somebody is using it now.'");
    addTopic("the new pens", "@S@'Fresh hurdle marks, fresh hoofprints, "
        "and no flock of mine nearby. I told Thalen before the tracks "
        "faded.'");
    addTopic("tally briefing", "@S@'Madoc is keeping the old muster "
        "ground. Wyn saw him use the keep's marking irons. Find out what "
        "the books say before you take it to Thalen.'");
    addTopic("tally accepted", "@D@You agree to examine the pens, find "
        "Wyn, and compare the keep's book with the split tallies.");
    addTopicEvent("tally accepted", "hadrathBeginFalseTally");
    addResponse("first conversation", "What do you think is happening?",
        "@S@'I count sheep for a living. I know when a count is wrong.'");
    addResponseTopic("first conversation",
        "What do you think is happening?", "the new pens");
    addResponse("first conversation", "May I look into the false tally?",
        "@D@You ask Daerwen to show you what she found.");
    addResponseTopic("first conversation",
        "May I look into the false tally?", "tally briefing");
    addResponse("tally briefing", "I will check the evidence.",
        "@D@You agree to follow the trail without accusing the wrong person.");
    addResponseTopic("tally briefing", "I will check the evidence.",
        "tally accepted");
}
