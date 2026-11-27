//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Mireth counts the sheep by "
        "the trough before she turns to you. @S@'One ewe wanders "
        "between my fold and the common. I will not call it theft "
        "because two chalk marks happen to name it.'");
    addTopic("the tally", "@S@'My brother Oren weighs the fleeces "
        "at the town approach. His slate should show the correction. "
        "If you find it, bring him the count, not an accusation.'");
    addResponse("first conversation", "Is wool missing?",
        "@S@'No bale has gone missing. We are checking the tally "
        "before the next weighing.'");
    addResponseTopic("first conversation", "Is wool missing?",
        "the tally");
    addResponse("the tally", "Where is Oren?",
        "@S@'At the Linwaeth entrance, south along this road. "
        "He can tell you why the same ewe is on both lists.'");
}
