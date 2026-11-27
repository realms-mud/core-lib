//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/areas/minlach/characters/quest-conversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Basil rolls his map closed and "
        "studies you over its edge. @S@'I am Basil, House Dalthren, "
        "Aegis. Your father sent you, so I will spare you the polite "
        "version: Minlach is not a supply cupboard. We ask before we "
        "take.'");
    addTopic("survey briefing", "@D@Basil opens the report copy and "
        "marks three lines on the map. @S@'I need the forest "
        "waystations, the coverage the town watch can actually "
        "provide, and the stores Minlach can spare without leaving its "
        "own people short. A map is useful. A map checked on foot is "
        "useful twice.'");
    addTopic("survey route", "@D@Basil points first to the forest trail, "
        "then to the watch roster and warehouse account. @S@'Check the "
        "records; do not promise anyone's labor or supplies for them.'");
    addTopic("survey accepted", "@D@Basil marks the three stops on his "
        "map. @S@'Bring back what the records support, even if the answer "
        "is that we must scale the plan down.'");
    addTopicEvent("survey accepted", "minlachBeginRoad");
    addTopic("survey findings", "@D@Basil compares your notes with his "
        "report. @S@'That gives us a workable picture, and leaves the "
        "decision where it belongs: with Minlach and the people doing "
        "the work.'");
    addTopic("repair plan", "@D@Basil annotates a short list of repairs. "
        "@S@'I will ask the town to approve these limited works and "
        "coordinate any local watch support.'");
    addTopicEvent("repair plan", "acceptRoadRepair");
    addTopic("stores reserved", "@D@Basil seals a copy of the account. "
        "@S@'I will keep the stores for Minlach and alter the Aegis "
        "patrol plan before asking for further support.'");
    addTopicEvent("stores reserved", "reserveStores");
    addTopic("Tharlen", "@D@Basil's expression closes. He glances toward "
        "Halgaladh, who has gone still beside you. @S@'Not here, and "
        "not as a road story. Your father served this company. When I "
        "can speak without turning his death into a rumor, I will.' "
        "@D@Halgaladh looks away, jaw set, but does not leave.");

    addResponse("first conversation", "Lord Argalen sent me to meet you.",
        "@D@You tell Basil that you have returned from Tol-Dhurath.");
    addResponsePrerequisite("first conversation",
        "Lord Argalen sent me to meet you.", ([
            "/areas/tol-dhurath/state-machine/tol-dhurath-quest.c":([
                "type":"quest"
            ])
        ]));
    addResponseTopic("first conversation",
        "Lord Argalen sent me to meet you.", "survey briefing");
    addResponse("first conversation",
        "Halgaladh wants to speak about Tharlen.",
        "@D@You tell Basil that Halgaladh has been quiet since the "
        "northern trail.");
    addResponseTopic("first conversation",
        "Halgaladh wants to speak about Tharlen.", "Tharlen");
    addResponse("survey briefing", "What should I inspect?",
        "@D@You ask Basil to mark the records and places he needs checked.");
    addResponseTopic("survey briefing", "What should I inspect?",
        "survey route");
    addResponse("survey route", "I will make the assessment.",
        "@D@You agree to check the route, watch, and stores without "
        "committing Minlach to support.");
    addResponseTopic("survey route", "I will make the assessment.",
        "survey accepted");
    addResponse("survey route", "I cannot take this on now.",
        "@D@Basil folds the map and leaves the survey open.");
    addResponse("first conversation", "I completed the road assessment.",
        "@D@You report the waystation, watch, and stores findings.");
    gateQuestResponse("first conversation",
        "I completed the road assessment.", "road-measure", "ready");
    addResponseTopic("first conversation",
        "I completed the road assessment.", "survey findings");
    addResponse("survey findings", "Recommend only limited road repairs.",
        "@D@You recommend a modest plan with local approval and support.");
    addResponseTopic("survey findings", "Recommend only limited road repairs.",
        "repair plan");
    addResponse("survey findings", "Reserve Minlach's stores.",
        "@D@You recommend protecting the town's stores and revising the "
        "Aegis patrol plan.");
    addResponseTopic("survey findings", "Reserve Minlach's stores.",
        "stores reserved");
}
