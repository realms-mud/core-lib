//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Ilsa stops dressing the granite. "
        "@S@'I know what happened to the lower pin. Father thinks silence "
        "is the same as loyalty. It is not.'");
    addTopic("testimony", "@S@'The quarry cart struck the signal staff "
        "when its wheel slipped at the turn. Father took the broken pin "
        "away and said the storm had done it.'");
    addTopicEvent("testimony", "recordIlsaTestimony");
    addResponse("first conversation", "What do you know about the pin?",
        "@D@You ask Ilsa to tell you what she saw.");
    addResponseTopic("first conversation",
        "What do you know about the pin?", "testimony");
}
