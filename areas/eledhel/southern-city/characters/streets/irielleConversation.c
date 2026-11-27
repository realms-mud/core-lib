//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Irielle tests the hook on her "
        "ladder. @S@'These lamps need checking before dusk.'");
    addTopic("street lamps", "@S@'The lamps along this row are tended "
        "by hand. I carry oil and a spare wick for each one.'");
    addTopic("pier three lamp", "@S@'That light is put out at the "
        "midnight change, then it burns again. Watch it and tell me "
        "what you find.'");
    addTopicEvent("pier three lamp", "beginPierLampInquiry");
    addTopic("keep Taren's secret", "@S@'I will let the matter rest. "
        "A light for the lost is not a threat to the row.'");
    addTopicEvent("keep Taren's secret", "keepTarenSecret");
    addResponse("first conversation", "Who looks after the lamps?",
        "@D@She nods toward the nearest post.");
    addResponseTopic("first conversation", "Who looks after the lamps?",
        "street lamps");
    addResponse("first conversation", "Why does the pier three lamp "
        "keep relighting?", "@D@Irielle lowers her voice.");
    addResponseTopic("first conversation",
        "Why does the pier three lamp keep relighting?",
        "pier three lamp");
    addResponse("first conversation", "Can you keep what I found quiet?",
        "@D@She waits for you to explain what happened.");
    addResponseTopic("first conversation",
        "Can you keep what I found quiet?", "keep Taren's secret");
}
