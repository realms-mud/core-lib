//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Iolo folds a letter and "
        "returns it to a stack of unanswered requests. @S@'Eleven "
        "letters to court. I have received one, and it was about a dog.'");
    addTopic("riders' silver", "@S@'A patrol cannot be paid in good "
        "intentions. Hester has kept the riders mounted, but I cannot "
        "ask her to do it forever.'");
    addResponse("first conversation", "Can I carry a letter?",
        "@S@'Take my next one to the Werric precinct at Linwaeth. "
        "Please bring back an answer.'");
    addResponseTopic("first conversation", "Can I carry a letter?",
        "riders' silver");
}
