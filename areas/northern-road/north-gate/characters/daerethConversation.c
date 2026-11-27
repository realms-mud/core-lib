//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Daereth tests the water against "
        "a finger-mark on his staff. @S@'The Alder Cut is high at the "
        "road and starved below it. That is not a quarrel; that is a "
        "blocked inlet.'");
    addTopic("the alder cut", "@S@'The gate road washes silt downhill "
        "every hard rain. I clear the grate; the city carts fill it "
        "again. We need the turn book and both keepers here together.'");
    addTopic("lead cut briefing", "@D@Daereth points at the dark mouth "
        "of an old stone drain under the road. @S@'That culvert is "
        "backing up again. I saw a curl of roof lead at the outfall. "
        "Someone is using the Lead Cut for a store.'");
    addTopicEvent("lead cut briefing", "northGateBeginLeadOnRoofs");
    addResponse("first conversation", "Why has the Alder Cut slowed?",
        "@D@You ask where the water is being lost.");
    addResponseTopic("first conversation",
        "Why has the Alder Cut slowed?", "the alder cut");
    addResponse("the alder cut", "What is the Lead Cut?",
        "@D@You ask about the culvert beneath the road.");
    addResponseTopic("the alder cut", "What is the Lead Cut?",
        "lead cut briefing");
}
