//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Haldis checks the seal on a "
        "thick book. @S@'The Roll records residency. It does not decide "
        "who is kind, deserving, or easy to live beside.'");
    addTopic("appeal ready", "@S@'The dates, the letter, and the claim "
        "notice are enough to decide this matter. What outcome do you "
        "recommend?'");
    addTopic("place restored", "@D@Haldis inks a correction beside "
        "the original entry. @S@'The record is restored. I will not "
        "erase the mistake; the next clerk should know it happened.'");
    addTopicEvent("place restored", "restoreWallRollPlace");
    addTopic("fair sale", "@D@Haldis draws up a fair sale agreement. "
        "@S@'The house will pass beyond the wall, but no one will take "
        "it from her by clerical trickery.'");
    addTopicEvent("fair sale", "arrangeFairHouseSale");
    addTopic("claim exposed", "@D@Haldis rejects the neighboring "
        "claim and records the attempt. @S@'The Roll is not a prize "
        "for whoever reaches my desk first.'");
    addTopicEvent("claim exposed", "exposeHouseClaim");

    addResponse("first conversation", "Can I appeal an entry?",
        "@D@You explain Tessaly's removal.");
    addResponseTopic("first conversation", "Can I appeal an entry?",
        "appeal ready");
    addResponsePrerequisite("first conversation", "Can I appeal an entry?",
        ([
            "struck from roll":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/central-city/quests/"
                    "struck-from-the-roll.c",
                "value":"ready"
            ])
        ]));
    addResponse("appeal ready", "Restore Tessaly to the Roll.",
        "@D@You recommend restoring her residency.");
    addResponseTopic("appeal ready", "Restore Tessaly to the Roll.",
        "place restored");
    addResponse("appeal ready", "Arrange a fair sale beyond the wall.",
        "@D@You recommend a sale at a fair price.");
    addResponseTopic("appeal ready", "Arrange a fair sale beyond the wall.",
        "fair sale");
    addResponse("appeal ready", "Reject the neighbor's claim.",
        "@D@You recommend rejecting the claim and recording it.");
    addResponseTopic("appeal ready", "Reject the neighbor's claim.",
        "claim exposed");
}
