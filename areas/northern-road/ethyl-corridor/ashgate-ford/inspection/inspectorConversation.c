//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Elaren closes a ledger "
        "without hurry. @S@'The vale is peaceful. We check loads "
        "and keep the carts moving; there is no cause to bar the "
        "road to a traveler.'");
    addTopic("approach", "@S@'Follow the marked lane north. "
        "The city wall is close beyond the next rise, and the "
        "public gate is open through the day.'");
    addResponse("first conversation", "Is entry restricted?",
        "@D@She gestures to the open lane.");
    addResponseTopic("first conversation",
        "Is entry restricted?", "approach");
}
