//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Wenlo turns his tally slate "
        "face-down. @S@'The quarry's work is stone, carts, and keeping "
        "the road supplied. What brings you to the dressing floor?'");
    addTopic("pin evidence", "@D@You lay out the split pin and the "
        "matching cart paint. Wenlo studies both, then looks toward "
        "the signal shelf.");
    addTopicEvent("pin evidence", "confrontWenlo");
    addTopic("confession", "@D@Wenlo sets the tally slate aside. "
        "@S@'My cart struck the staff. I hid it because the contract "
        "was the quarry's winter work. I will pay for the iron pin "
        "and tell Mairen myself.'");
    addTopicEvent("confession", "persuadeConfession");
    addResponse("first conversation", "What happened at the signal staff?",
        "@D@You describe the pin and cart paint you found.");
    addResponseTopic("first conversation",
        "What happened at the signal staff?", "pin evidence");
    addResponse("pin evidence", "Tell Mairen and pay for a new pin.",
        "@D@You ask Wenlo to make his own account and cover the repair.");
    addResponseTopic("pin evidence",
        "Tell Mairen and pay for a new pin.", "confession");
}
