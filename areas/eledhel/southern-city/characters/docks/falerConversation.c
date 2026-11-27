//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Faler checks two berth marks on "
        "the slate. @S@'The next boat has room to come alongside.'");
    addTopic("berth records", "@S@'We note each arrival and departure. "
        "The quay crew needs to know which berth is free.'");
    addTopic("report pier lamp", "@S@'If the lantern is being used "
        "outside the law, I can enter a report and issue the small fine.'");
    addTopicEvent("report pier lamp", "reportPierLamp");
    addResponse("first conversation", "How do you track the boats?",
        "@D@He points to the marks beside each berth.");
    addResponseTopic("first conversation", "How do you track the boats?",
        "berth records");
    addTopic("gate berth chit", "@S@'I have marked a berth as available "
        "and entered your name as the bearer. This will show you how "
        "the harbor records its arrivals.'");
    addTopicEvent("gate berth chit", "deliverBerthChit");
    addResponse("first conversation", "Can you record this gate chit?",
        "@D@Faler checks the berth slate and the seal on the chit.");
    addResponseTopic("first conversation",
        "Can you record this gate chit?", "gate berth chit");
    addResponse("first conversation",
        "Can you record what I saw at pier three?",
        "@D@Faler opens a clean line in his ledger.");
    addResponseTopic("first conversation",
        "Can you record what I saw at pier three?", "report pier lamp");
}
