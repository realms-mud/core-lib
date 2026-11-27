//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Sabeth watches Pinch nose along "
        "the stones. @S@'He finds the tracks. Duchess decides whether "
        "they matter.'");
    addTopic("rat season", "@S@'I'm paid by the tail, and the tails "
        "are few while the rats are getting fat. Follow their tracks "
        "and check the bread in the old dry chamber before you draw "
        "a conclusion.'");
    addTopic("tell Sabeth", "@S@'I'll sell the finding to Fethil. "
        "Pinch can smell a fair count on you.'");
    addTopic("warn the feeders", "@S@'I'll leave a warning. If they "
        "move the bread, the rats will have to forage again.'");
    addTopicEvent("rat season", "beginRatSeason");
    addResponse("first conversation", "Why are the rats getting fat?",
        "@D@Sabeth taps the empty end of her tail sack.");
    addResponseTopic("first conversation",
        "Why are the rats getting fat?", "rat season");

    addResponse("rat season", "Tell Sabeth what the evidence shows.",
        "@D@You report what you found in the dry chamber.");
    addResponseTopic("rat season",
        "Tell Sabeth what the evidence shows.", "tell Sabeth");
    addResponse("rat season", "Leave a warning for whoever feeds them.",
        "@D@You ask Sabeth to leave a warning by the bread.");
    addResponseTopic("rat season",
        "Leave a warning for whoever feeds them.", "warn the feeders");

    addTopicEvent("tell Sabeth", "tellSabeth");
    addTopicEvent("warn the feeders", "warnFeeders");

    addTopic("wat's way out", "@S@'Wat is hiding in the outfall rooms. "
        "The tide is turning, and he needs to leave before the channels "
        "fill. Take him here or to the Halls.'");
    addTopicEvent("wat's way out", "beginWatRescue");
    addResponse("first conversation", "Can you help Wat leave the crew?",
        "@D@Sabeth looks toward the eastern culvert.");
    addResponseTopic("first conversation",
        "Can you help Wat leave the crew?", "wat's way out");

    addTopic("take Wat to Sabeth", "@S@'I'll teach him the trade. "
        "He'll be my apprentice, not their witness.'");
    addTopicEvent("take Wat to Sabeth", "takeWatToSabeth");
    addResponse("wat's way out", "Bring Wat here to learn ratcatching.",
        "@D@You tell Sabeth you have Wat with you.");
    addResponseTopic("wat's way out",
        "Bring Wat here to learn ratcatching.", "take Wat to Sabeth");
}
