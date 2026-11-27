//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Sister Caelwen checks the "
        "cistern ledger before looking up. @S@'The church keeps its "
        "doors open, and its water measured.'");
    addTopic("cistern reading", "@S@'Would you read the morning gauge "
        "for me? The last mark does not agree with the draw slate. "
        "Record what you see, not what you suspect.'");
    addTopicEvent("cistern reading", "beginCisternMeasure");
    addResponse("first conversation", "May I help with the water tally?",
        "@D@Caelwen opens the ledger to a page of careful measurements.");
    addResponseTopic("first conversation",
        "May I help with the water tally?", "cistern reading");
    addTopic("sea-bell", "@S@'The sea-bell tolls for boats that do not "
        "return. Its crack is old, but the sound still carries.'");
    addResponse("first conversation", "What is the bell for?",
        "@D@Caelwen glances up toward the tower.");
    addResponseTopic("first conversation", "What is the bell for?",
        "sea-bell");
    addTopic("make pier lamp a church light", "@S@'If the lamp is "
        "kept for the lost, the church can tend it under its own name.'");
    addTopicEvent("make pier lamp a church light",
        "makePierLampChurchLight");
    addResponse("first conversation",
        "Could the church take responsibility for the pier lamp?",
        "@D@Caelwen considers the request.");
    addResponseTopic("first conversation",
        "Could the church take responsibility for the pier lamp?",
        "make pier lamp a church light");
}
