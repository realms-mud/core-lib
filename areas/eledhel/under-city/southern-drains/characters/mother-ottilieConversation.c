//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Mother Ottilie checks a row of "
        "chalk marks. @S@'The Physic Garden gets blamed whenever the "
        "water rises. I would rather check the dates first.'");
    addTopic("garden runoff", "@S@'The lower garden channel was changed "
        "before the complaints began. Inspect the tallies and the sump; "
        "then decide whether to remove the plank or fit a shared sluice.'");
    addTopicEvent("garden runoff", "beginRainReview");
    addResponse("first conversation", "Tell me about the garden runoff.",
        "@D@Ottilie points toward the marked channel.");
    addResponseTopic("first conversation",
        "Tell me about the garden runoff.", "garden runoff");

    addTopic("break the dam", "@S@'If you remove the plank, the old "
        "channel will carry the water again. The garden must watch the "
        "level closely.'");
    addTopicEvent("break the dam", "breakTheDam");
    addTopic("fit a shared sluice", "@S@'A fitted sluice will divide the "
        "flow. It takes longer to install, but neither channel is left "
        "without water.'");
    addTopicEvent("fit a shared sluice", "fitSharedSluice");
    addResponse("garden runoff", "Break the dam and reopen the channel.",
        "@D@You describe the old channel's route.");
    addResponseTopic("garden runoff",
        "Break the dam and reopen the channel.", "break the dam");
    addResponse("garden runoff", "Fit a shared sluice.",
        "@D@You propose a measured split between the channels.");
    addResponseTopic("garden runoff", "Fit a shared sluice.",
        "fit a shared sluice");
}
