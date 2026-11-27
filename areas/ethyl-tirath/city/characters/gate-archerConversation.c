//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Dessa keeps one hand on the "
        "bow stave. @S@'I can see the road from here. The inspector "
        "handles the questions; I watch the approaches.'");
    addTopic("watch", "@S@'The wall gives a clear view across the vale. "
        "At night we use paired lamps, not shouted calls, so a change "
        "in the watch does not unsettle the whole street.'");
    addTopic("archers", "@S@'Ready means able to act, not eager to. "
        "Most days the hardest thing I do is keep gulls off the tower "
        "roof.'");
    addResponse("first conversation", "What do you watch for?",
        "@D@She looks past the road toward the distant ridge.");
    addResponseTopic("first conversation", "What do you watch for?",
        "watch");
    addResponse("first conversation", "Are the archers ready to fire?",
        "@D@Dessa checks the string and lowers her bow again.");
    addResponseTopic("first conversation", "Are the archers ready to fire?",
        "archers");
}
