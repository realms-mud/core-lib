//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Annest sorts dried leaves "
        "into a shallow basket. @S@'Comfrey for bones, willow for fever, "
        "and quiet for everything else.'");
    addTopic("the night track", "@S@'I have seen lamps move through "
        "the south wood. Not patrol lamps. Those riders know better than "
        "to hide their light.'");
    addResponse("first conversation", "Can you help an injured rider?",
        "@S@'Bring them here before pride makes the injury worse.'");
    addResponseTopic("first conversation",
        "Can you help an injured rider?", "the night track");
}
