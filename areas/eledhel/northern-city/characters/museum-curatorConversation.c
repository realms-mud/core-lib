//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

private string questStateKey =
    "/areas/eledhel/northern-city/museum/quests/"
    "weeping-figurehead.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Osric straightens a small label "
        "beside a display case. @S@'The museum keeps a modest record of "
        "the capital and the coast around it.'");
    addTopic("harbor displays", "@S@'The harbor objects tell of work "
        "as much as trade: nets, fittings, and tools repaired until "
        "their owners could afford new ones.'");
    addTopic("careful history", "@S@'A display label tells you what "
        "the evidence supports. Where accounts disagree, the difference "
        "belongs in the record too.'");
    addTopic("weeping figurehead", "@S@'The figurehead came from a "
        "working harbor vessel. Its paint is old, but the wood is sound. "
        "People call it a weeping maid when storm spray marks the face.'");
    addTopic("salt evidence", "@D@Osric studies the pale crust you "
        "describe. @S@'Salt spray through a cracked skylight explains "
        "the marks. I will not label a leak as a haunting.'");
    addTopicPrerequisite("salt evidence", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"cause found"
        ])
    ]));
    addTopic("repair skylight", "@D@You explain the salt spray and the "
        "cracked pane. @S@'Aubret, the glassblower in the southern "
        "city, can cut a proper replacement. The figurehead need not "
        "suffer for a story.'");
    addTopicEvent("repair skylight", "repairSkylight");
    addTopicPrerequisite("repair skylight", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"cause found"
        ])
    ]));
    addTopic("preserve figurehead", "@D@You ask Osric to leave the "
        "cracked skylight as it is. @S@'The visitors do pay to see the "
        "weeping maid. I cannot pretend that is good care, but I will "
        "keep the label honest.'");
    addTopicEvent("preserve figurehead", "preserveFigurehead");
    addTopicPrerequisite("preserve figurehead", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"cause found"
        ])
    ]));

    addResponse("first conversation", "What is in the harbor displays?",
        "@D@You nod toward the cases nearest the entrance.");
    addResponseTopic("first conversation",
        "What is in the harbor displays?", "harbor displays");
    addResponse("first conversation", "How do you decide what is true?",
        "@S@'We keep the evidence with the claim and distinguish "
        "a documented fact from a likely explanation.'");
    addResponseTopic("first conversation",
        "How do you decide what is true?", "careful history");
    addResponse("first conversation",
        "What is the weeping figurehead?",
        "@D@You ask about the painted figurehead in the harbor gallery.");
    addResponseTopic("first conversation",
        "What is the weeping figurehead?", "weeping figurehead");
    addResponse("first conversation",
        "I found salt beneath the cracked skylight.",
        "@D@You tell Osric what you found on the roof walk.");
    addResponseTopic("first conversation",
        "I found salt beneath the cracked skylight.", "salt evidence");
    addResponse("first conversation", "Have the skylight repaired.",
        "@D@You recommend protecting the figurehead.");
    addResponseTopic("first conversation", "Have the skylight repaired.",
        "repair skylight");
    addResponse("first conversation",
        "Leave it as it is for the visitors.",
        "@D@You decide to preserve the attraction.");
    addResponseTopic("first conversation",
        "Leave it as it is for the visitors.", "preserve figurehead");
    addResponse("harbor displays", "Are these objects from one ship?",
        "@S@'No. The collection is assembled from different people "
        "and times. We label each known origin separately.'");
    addResponseTopic("harbor displays",
        "Are these objects from one ship?", "careful history");
}
