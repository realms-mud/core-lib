//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Mereneth rubs a dark line of "
        "silt from his thumb. @S@'My tenants had no carrots last summer. "
        "The sluice stones moved at night. I will not tell you I did "
        "not move them.'");
    addTopic("the low cut", "@S@'The water turn was written for a "
        "wetter year. I shifted the lower stone so our beds could drink. "
        "I know what the book says. I also know what a dry field costs.'");
    addResponse("first conversation", "What changed at the sluice?",
        "@D@You ask Mereneth about the stones.");
    addResponseTopic("first conversation",
        "What changed at the sluice?", "the low cut");
}
