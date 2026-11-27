//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

private string questStateKey =
    "/areas/eledhel/south-coast-one/souterrain/quests/"
    "behind-the-cheese.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Grandmother said the earth-house "
        "keeps cheese cold and secrets colder.'");
    addTopic("the second passage", "@S@'I found a second passage behind "
        "the shelves. It is older than this house. There is a hearth, a "
        "sealed niche, and something living in the dark.'");
    addTopicEvent("the second passage", "beginBehindTheCheese");
    addTopic("I found the older passage", "@D@You tell Lowenna that you "
        "have followed the gap behind the shelves. @S@'Then you have "
        "seen the old hearth. The niche is just beyond it.'");
    addTopicEvent("I found the older passage", "recordSecondPassage");
    addTopicPrerequisite("I found the older passage", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"started"
        ])
    ]));
    addTopic("the sealed niche", "@D@You describe the stonework around "
        "the niche. @S@'That capstone has held for generations. I will "
        "not ask you to disturb it.'");
    addTopicEvent("the sealed niche", "examineNiche");
    addTopicPrerequisite("the sealed niche", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"second passage found"
        ])
    ]));
    addTopic("leave the niche sealed", "@D@You leave the old capstone "
        "in place. @S@'Thank you. The house has kept its quiet.'");
    addTopicEvent("leave the niche sealed", "leaveNicheSealed");
    addTopicPrerequisite("leave the niche sealed", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"niche examined"
        ])
    ]));
    addTopic("open the niche", "@D@You lift the capstone and find old "
        "shore tools and a tide stick within. Lowenna gives you a round "
        "of her ewe's-milk cheese. @S@'The tide marks may still help "
        "Anor's chapel.'");
    addTopicEvent("open the niche", "openNiche");
    addTopicPrerequisite("open the niche", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"niche examined"
        ])
    ]));
    addResponse("first conversation", "Tell me about the passage behind "
        "the shelves.", "@D@You ask Lowenna about the older passage.");
    addResponseTopic("first conversation",
        "Tell me about the passage behind the shelves.",
        "the second passage");
    addResponse("first conversation", "I found the older passage.",
        "@D@You return to Lowenna after exploring the old passage.");
    addResponseTopic("first conversation", "I found the older passage.",
        "I found the older passage");
    addResponse("first conversation", "I examined the sealed niche.",
        "@D@You tell Lowenna that you have examined the capstone.");
    addResponseTopic("first conversation",
        "I examined the sealed niche.", "the sealed niche");
    addResponse("first conversation", "I will leave the niche sealed.",
        "@D@You decide not to disturb the niche.");
    addResponseTopic("first conversation",
        "I will leave the niche sealed.", "leave the niche sealed");
    addResponse("first conversation", "I will open the niche.",
        "@D@You decide to lift the capstone.");
    addResponseTopic("first conversation",
        "I will open the niche.", "open the niche");
}
