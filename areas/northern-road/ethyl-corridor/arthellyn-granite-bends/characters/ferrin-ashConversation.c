//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Ferrin tests a dark iron bar "
        "against the curve of a wheel tyre. @S@'North-pass iron holds "
        "an edge well. I keep a little for pins and fittings.'");
    addTopic("forge pin", "@D@Ferrin measures the old staff ring and "
        "draws a short length of north-pass iron from his rack. He "
        "forges a replacement pin to fit the lower ring.");
    addTopicEvent("forge pin", "forgeLowerPin");
    addResponse("first conversation", "Can you forge a signal pin?",
        "@D@You tell Ferrin about the split pin and ask him to make "
        "a replacement from the north-pass iron.");
    addResponseTopic("first conversation", "Can you forge a signal pin?",
        "forge pin");
}
