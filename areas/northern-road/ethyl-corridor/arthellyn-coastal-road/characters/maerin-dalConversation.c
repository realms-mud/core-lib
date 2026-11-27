//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Maerin wipes salt from her hands "
        "and studies the coast behind you. @S@'I know the shore track "
        "and every safe place to wait out the tide. What do you need?'");
    addTopic("the tide", "@S@'The cove is safe on the ebb. When kelp "
        "floats free and the foam begins to climb, stay on the upper "
        "path. The marked west trail is not a descent.'");
    addTopic("the road", "@S@'Keep to the gravel until the firs begin. "
        "A spring and a dry landing lie west of the road. North of the "
        "ridge, watch for snowmelt across the track.'");
    addResponse("first conversation", "Is the west trail safe?",
        "@D@Maerin points toward the warning board. "
        "@S@'It ends above the sea. Use the marked road instead.'");
    addResponseTopic("first conversation", "Is the west trail safe?",
        "the tide");
    addResponse("first conversation", "Where can I rest?",
        "@D@She gestures toward the cove shelter. "
        "@S@'The dry landing has a hearth and fresh water.'");
}
