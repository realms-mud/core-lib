//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Erulasse tests a knot and checks "
        "the line against the marks on the quay. @S@'She anticipates "
        "the wind. I anticipate her.'");
    addTopic("the crew", "@S@'A crew is a promise made in small tasks. "
        "Check the line, call the depth, and say when the weather turns.'");
    addResponse("first conversation", "Do you sail with Arwaniel?",
        "@D@You ask how the Ellivar's crew works together.");
    addResponseTopic("first conversation", "Do you sail with Arwaniel?",
        "the crew");
}
