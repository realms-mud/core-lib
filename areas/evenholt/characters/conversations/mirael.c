//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Mirael listens until you finish, "
        "then rests her hand beside the stream. @S@'Fear grows when "
        "nobody is allowed to name it. Say what you have seen plainly.'");
    addTopic("the stream", "@S@'The water does not answer every "
        "question. It does show which way the ground carries what "
        "we pour into it.'");
    addTopic("counsel", "@D@She studies the path before replying. "
        "@S@'Protect the person who has least room to choose. That "
        "does not mean pretending the choice has no cost.'");
    addResponse("first conversation", "What are you listening for?",
        "@D@You ask why she watches the stream.");
    addResponseTopic("first conversation", "What are you listening for?",
        "the stream");
    addResponse("first conversation", "How do you make a hard choice?",
        "@D@You ask what counsel she would give a frightened traveler.");
    addResponseTopic("first conversation", "How do you make a hard choice?",
        "counsel");
}
