//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Lowri brushes straw from her "
        "sleeve. @S@'The tenure says a rider. The horse has never asked "
        "whether I am a boy.'");
    addTopic("Ghost", "@S@'The gray stallion throws everyone because "
        "everyone comes at him like a challenge. I think he wants a "
        "quiet hand.'");
    addResponse("first conversation", "What do you want from the keep?",
        "@S@'One chance to ride the patrol loop and bring back a proper "
        "report.'");
    addResponseTopic("first conversation",
        "What do you want from the keep?", "Ghost");
}
