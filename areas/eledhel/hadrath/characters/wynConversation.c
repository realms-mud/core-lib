//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/eledhel/hadrath/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Wyn keeps one eye on the "
        "tower door. @S@'If I go back, I am a deserter. If I stay, I am "
        "a ghost. Pick one for me.'");
    addTopic("what he saw", "@S@'Fresh cattle in the old pens. The "
        "marking irons had the keep's sign. Madoc told me to forget it.'");
    addTopicEvent("what he saw", "secureTallyWitness");
    addResponse("first conversation", "Will you speak to Captain Thalen?",
        "@S@'If you walk beside me, and if he hears the whole of it.'");
    addResponseTopic("first conversation",
        "Will you speak to Captain Thalen?", "what he saw");
}
