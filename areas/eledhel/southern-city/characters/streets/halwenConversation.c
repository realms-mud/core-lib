//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Halwen spins the repaired wheel "
        "once. @S@'The axle turns cleanly now.'");
    addTopic("wheel repairs", "@S@'A cart wheel must run true under "
        "load. The wainwright checks the hub before replacing a spoke.'");
    addResponse("first conversation", "What was wrong with the wheel?",
        "@D@He points to the new spoke.");
    addResponseTopic("first conversation", "What was wrong with the wheel?",
        "wheel repairs");
    addTopic("maker's mark checked", "@S@'The hub bears my maker's "
        "mark. I made it for Tobin's cart, and the wheel failed at "
        "the spoke, not at the hub.'");
    addTopicEvent("maker's mark checked", "inspectWheelwrightMark");
    addResponse("first conversation", "Can you check this maker's mark?",
        "@D@Halwen compares the mark on the wheel to his workshop stamp.");
    addResponseTopic("first conversation",
        "Can you check this maker's mark?", "maker's mark checked");
    addTopic("gate wheel chit", "@S@'The hub mark is genuine and the "
        "wheel runs true. That is what this chit asks me to certify.'");
    addTopicEvent("gate wheel chit", "deliverWheelChit");
    addResponse("first conversation", "Can you check this gate chit?",
        "@D@Halwen compares the chit with her wheel-shop mark.");
    addResponseTopic("first conversation",
        "Can you check this gate chit?", "gate wheel chit");
}
