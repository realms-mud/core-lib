//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Tovan taps the creek gauge with "
        "his staff. @S@'The water is rising, but the marked ford is "
        "still sound. Ask before taking the ridge path.'");
    addTopic("the ford", "@S@'Use the blue stones and cross in daylight. "
        "If the water covers the middle marker, wait at the dry hut. "
        "It is there for exactly that reason.'");
    addTopic("the ridge", "@S@'The eastern track is a false lead. It "
        "runs out above a gorge. Follow my cairns to the lookout, then "
        "return to the main road.'");
    addResponse("first conversation", "Can I cross the creek?",
        "@D@Tovan points to the blue stones. "
        "@S@'Only if the middle marker is clear.'");
    addResponseTopic("first conversation", "Can I cross the creek?",
        "the ford");
    addResponse("first conversation", "Where is the safe shelter?",
        "@D@He points toward the fir-covered side trail. "
        "@S@'The stone hut has a hearth and clean spring water.'");
}
