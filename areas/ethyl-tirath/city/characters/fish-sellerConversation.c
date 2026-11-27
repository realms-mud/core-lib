//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Nimeth replaces a reed "
        "lining in one of the baskets. @S@'Fresh catch comes in early. "
        "I keep the stall clean and the scales in plain view.'");
    addTopic("fish", "@S@'The boats bring more than one kind of fish. "
        "The smaller catches go quickly to local kitchens; the larger "
        "ones are marked for the inns and ships.'");
    addTopic("harbor", "@S@'The docks are close, but I buy only what "
        "can be sold before the day warms. The harbor office keeps "
        "the berths moving.'");
    addResponse("first conversation", "What came in this morning?",
        "@D@She nods toward the baskets and their chalk marks.");
    addResponseTopic("first conversation", "What came in this morning?",
        "fish");
    addResponse("first conversation", "Do you work at the docks?",
        "@D@Nimeth wipes her hands before answering.");
    addResponseTopic("first conversation", "Do you work at the docks?",
        "harbor");
}
