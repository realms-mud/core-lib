//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Halen folds the route chart "
        "and points north along the gravel. @S@'The road is kept "
        "open. The shelf is cold, though; water skins freeze on "
        "clear nights, and the wind can hide a slick patch.'");
    addTopic("the guide marks", "@S@'The small cairns mark places "
        "where the trail is firm, not a secret route. Stay with "
        "the road if the cloud comes down.'");
    addTopic("the melt stream", "@S@'The water runs quick below "
        "the east shelf. The stepping stones are sound in ordinary "
        "weather. After a hard thaw, use the lower bank and take "
        "your time.'");
    addTopic("the fir shelter", "@D@He gestures toward the timber "
        "windbreak. @S@'It is for travelers caught by weather. "
        "Leave the dry wood stacked and it will serve the next "
        "person too.'");
    addResponse("first conversation", "Is the road dangerous?",
        "@S@'Not usually. The weather changes faster than the "
        "wildlife does. Keep to the marked grade and watch your "
        "footing near the melt.'");
    addResponse("first conversation", "What do the cairns mark?",
        "@D@Halen follows your glance to the small stones.");
    addResponseTopic("first conversation", "What do the cairns mark?",
        "the guide marks");
    addResponse("first conversation", "Where can I cross the stream?",
        "@D@He points toward the sound of running water.");
    addResponseTopic("first conversation", "Where can I cross the stream?",
        "the melt stream");
    addResponse("first conversation", "Can I use the shelter?",
        "@D@Halen gestures toward the timber windbreak.");
    addResponseTopic("first conversation", "Can I use the shelter?",
        "the fir shelter");
}
