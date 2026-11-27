//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Taren watches a lamp burn at the "
        "end of the quay. @S@'The road carries more than cargo.'");
    addTopic("old voyages", "@S@'I sailed the southern coast for years. "
        "A calm berth and a sound rope are worth more than fine paint.'");
    addTopic("son's lamp", "@S@'My boy went out with a crab boat and "
        "never came back. I keep one light for him.'");
    addResponse("first conversation", "What do you remember of sailing?",
        "@D@He smiles at the sound of the rigging.");
    addResponseTopic("first conversation", "What do you remember of sailing?",
        "old voyages");
    addResponse("first conversation", "Why do you watch the pier lamp?",
        "@D@His gaze settles on the water.");
    addResponseTopic("first conversation", "Why do you watch the pier lamp?",
        "son's lamp");
}
