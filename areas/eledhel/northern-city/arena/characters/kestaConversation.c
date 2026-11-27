//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Kesta rests a blunted practice "
        "staff against the wall. @S@'They call me the Wall. The other "
        "one doesn't hit back.'");
    addTopic("champion challenge", "@S@'Hardwin says you finished the "
        "ladder. If you want a friendly bout, ask for one. We stop "
        "when either of us says stop.'");
    addTopic("champion accepted", "@D@Kesta offers you a padded staff "
        "and waits for your clear signal.");
    addTopicEvent("champion accepted", "acceptKestaBout");
    addTopic("champion declined", "@D@Kesta nods and puts the staff "
        "away. @S@'A wise fighter knows when the work is done.'");
    addTopicEvent("champion declined", "declineKestaBout");
    addResponse("first conversation", "May I challenge you?",
        "@D@You ask Kesta about a friendly final bout.");
    addResponseTopic("first conversation", "May I challenge you?",
        "champion challenge");
    addResponse("champion challenge", "I accept the friendly bout.",
        "@D@Kesta offers you the padded staff.");
    addResponseTopic("champion challenge", "I accept the friendly bout.",
        "champion accepted");
    addResponse("champion challenge", "I will stop here.",
        "@D@Kesta puts the practice staff away.");
    addResponseTopic("champion challenge", "I will stop here.",
        "champion declined");
}
