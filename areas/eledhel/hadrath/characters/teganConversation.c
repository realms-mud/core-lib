//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Mother Tegan brushes dust "
        "from the riders' names. @S@'Every name on this wall rode out "
        "of that gate. Say them slowly.'");
    addTopic("the memorial", "@S@'Two names were never cut here. "
        "The old ledgers may say who they were.'");
    addResponse("first conversation", "Can I help?",
        "@S@'Ask Emrys whether the record room lists the two missing "
        "riders.'");
    addResponseTopic("first conversation", "Can I help?", "the memorial");
}
