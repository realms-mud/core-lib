//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Adereth wipes flour from a small "
        "wooden measure. @S@'Two of my mill tallies came back soaked. "
        "The race has carried off stranger things, but I would like to "
        "know where these went.'");
    addTopic("the mill race", "@S@'The stream turns our waterwheel "
        "before it runs under the road. Oats and rye come here from "
        "the farms, and the ground meal goes back out by cart.'");
    addTopic("the tally", "@S@'Three cuts at the end, one at the side. "
        "That is my mark. If you found one by the little bridge, look "
        "at the strap groove; a split there would explain a lost sack "
        "without accusing a drover.'");
    addTopic("the road", "@S@'West is the drovers' rest. East is the "
        "wool commons and the long road to Linwaeth.'");
    addResponse("first conversation", "What is a mill tally?",
        "@S@'A cut mark on a tag that travels with each measured sack.'");
    addResponseTopic("first conversation", "What is a mill tally?",
        "the tally");
    addResponse("first conversation", "What runs beside the road?",
        "@S@'The mill race. It turns the wheel before joining the brook.'");
    addResponseTopic("first conversation", "What runs beside the road?",
        "the mill race");
}
