//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

private string RavenQuest =
    "/areas/argalen-keep/quests/raven-is-missing.c";

/////////////////////////////////////////////////////////////////////////////
protected void gateQuestResponse(string topic, string response,
    string state)
{
    addResponsePrerequisite(topic, response, ([
        "local assignment":([
            "type":"quest state",
            "state key":RavenQuest,
            "value":state
        ])
    ]));
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Alana looks up from the small "
        "wooden figures on the windowsill. @S@'You came back! I had "
        "something to show you, but the raven has gone missing.'");
    addTopic("missing raven", "@D@She points to an empty space between "
        "the other carvings. @S@'Halgaladh made it for me. Bramble was "
        "in here this morning, so perhaps he took it to his bed.'");
    addTopic("raven search accepted", "@D@Alana gives you a solemn nod. "
        "@S@'Please look in the kennels. Bramble is not meant to chew "
        "my things, even if he is very old.'");
    addTopicEvent("raven search accepted", "beginRavenMissing");
    addTopic("raven found", "@D@Alana peers at the chewed carving, then "
        "looks up at you. @S@'You found him! He looks a little worse "
        "for wear.'");
    addTopic("raven returned", "@D@Alana takes the raven gently in both "
        "hands. @S@'His wing is rough, but he is still my raven. I will "
        "keep him on the higher shelf this time.'");
    addTopicEvent("raven returned", "returnRaven");
    addTopic("recarve requested", "@D@Alana smiles at the suggestion. "
        "@S@'Halgaladh could make another on the road. I will keep this "
        "one too. Bramble should have something to remember him by.'");
    addTopicEvent("recarve requested", "askHalgaladh");

    addResponse("first conversation", "What has gone missing?",
        "@D@You ask about the empty place on the windowsill.");
    addResponseTopic("first conversation", "What has gone missing?",
        "missing raven");
    addResponse("missing raven", "I will look in the kennels.",
        "@D@You agree to search for the little carving.");
    addResponseTopic("missing raven", "I will look in the kennels.",
        "raven search accepted");
    addResponse("first conversation", "I found your raven.",
        "@D@You tell her what you found in Bramble's bed.");
    gateQuestResponse("first conversation", "I found your raven.",
        "raven found");
    addResponseTopic("first conversation", "I found your raven.",
        "raven found");
    addResponse("raven found", "I will give it back as it is.",
        "@D@You offer the chewed figure back to Alana.");
    addResponseTopic("raven found", "I will give it back as it is.",
        "raven returned");
    addResponse("raven found", "Could Halgaladh carve another?",
        "@D@You ask whether Halgaladh might make a replacement.");
    addResponseTopic("raven found", "Could Halgaladh carve another?",
        "recarve requested");
}
