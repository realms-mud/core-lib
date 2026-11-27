//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/eledhel/hadrath/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Madoc stirs the cookfire and "
        "does not look up. @S@'Riders get hungry. Somebody has to think "
        "about that.'");
    addTopic("the pens", "@S@'Old ground, old hurdles. Daerwen sees "
        "hoofprints because she looks for them. That does not make them "
        "a crime.'");
    addTopicEvent("the pens", "inspectTallyPens");
    addResponse("first conversation", "Why are fresh pens there?",
        "@S@'Ask the quartermaster. I take orders, not accounts.'");
    addResponseTopic("first conversation", "Why are fresh pens there?",
        "the pens");
}
