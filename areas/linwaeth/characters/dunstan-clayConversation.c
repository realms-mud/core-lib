//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Quiet night. Very quiet. "
        "Nothing to see. Go to bed.'");
    addTopic("south gate", "@S@'I watch the road. Carts come and go; "
        "I am not paid to count every crate.'");
    addResponse("first conversation", "What happens at the transfer ground?",
        "@S@'Nothing, if the night is quiet. And the night is quiet.'");
    addResponseTopic("first conversation",
        "What happens at the transfer ground?", "south gate");
}
