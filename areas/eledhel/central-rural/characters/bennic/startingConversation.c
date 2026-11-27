//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/eledhel/central-rural/characters/"
    "quest-conversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Bennic tests a short bar against "
        "the anvil. It answers with a flat, breathy note. @S@'That is "
        "not a sound good iron makes.'");
    addTopic("the broken share", "@S@'Idel's nephew Ollo was beside the "
        "field when the ploughshare snapped. He is mending, thank the "
        "gods. I made the share, but the bar came from a drover after "
        "dark, and I did not ask enough questions.'");
    addTopic("iron investigation", "@D@Bennic lays the broken tang on "
        "a cloth. @S@'There is no assay stamp. Someone cut a three-prong "
        "mark into it after the forge. If you help me trace the bars, "
        "start with the mill pin and the old cellar tally.'");
    addTopicEvent("iron investigation", "beginIron");
    addTopic("good iron", "@S@'Good iron rings clear. This batch coughs. "
        "I will pay for a proper tool when the farm's accounts recover; "
        "I will not pretend the bad bar was sound.'");
    addTopic("cache report", "@D@Bennic listens without interrupting. "
        "@S@'You found the mark, the cellar, and the wheel ruts. Now "
        "choose what happens to Jory. He drove the cart, but he did not "
        "make the iron or set the price.'");
    addTopic("watch report", "@S@'Take the cache and the slate to the "
        "west-gate watch. Ask them to protect the farms and not to make "
        "a spectacle of a debtor.'");
    addTopicEvent("watch report", "reportIronCarriers");
    addTopic("Jory's debt", "@S@'If Jory gives up the Back Lane drop, "
        "I will help you clear what he owes for the cart. He should "
        "answer for his part, not carry the whole network.'");
    addTopicEvent("Jory's debt", "helpJory");
    addTopic("buy the bars", "@S@'I can use the bars, but buying them "
        "ends this trail here. It keeps another bad tool from reaching "
        "the fields; it will not tell us who brought them.'");
    addTopicEvent("buy the bars", "keepIron");
    addResponse("first conversation", "What happened to the ploughshare?",
        "@D@You ask about the split metal on his cloth.");
    addResponseTopic("first conversation",
        "What happened to the ploughshare?", "the broken share");
    addResponse("the broken share", "Can I help find the source?",
        "@D@Bennic offers the marked tang and a careful account.");
    addResponseTopic("the broken share", "Can I help find the source?",
        "iron investigation");
    addResponse("first conversation", "How do you judge a bar?",
        "@D@You ask about the note the iron made.");
    addResponseTopic("first conversation", "How do you judge a bar?",
        "good iron");
    addResponse("first conversation", "I found the cellar cache.",
        "@D@You describe the tally, bars, and fresh tracks.");
    gateQuestResponse("first conversation",
        "I found the cellar cache.", "iron-that-coughs", "ready");
    addResponseTopic("first conversation", "I found the cellar cache.",
        "cache report");
    addResponse("cache report", "Tell the west-gate watch.",
        "@D@You hand over the confirmed marks and location.");
    addResponseTopic("cache report", "Tell the west-gate watch.",
        "watch report");
    addResponse("cache report", "Help Jory pay the cart debt.",
        "@D@You offer a fair way for Jory to cooperate.");
    addResponseTopic("cache report", "Help Jory pay the cart debt.",
        "Jory's debt");
    addResponse("cache report", "Buy the bars for the farm smithy.",
        "@D@You decide to stop the bad iron at the cost of the trail.");
    addResponseTopic("cache report",
        "Buy the bars for the farm smithy.", "buy the bars");
}
