//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Gaelrich shifts half a pace "
        "between you and Vargath. @S@'My lord means you are dismissed. "
        "If you have a petition, make it brief.'");
    addTopic("the garrison", "@S@'I assign the watches and check "
        "the gates. A quiet shift is a successful shift. The men "
        "know their posts.'");
    addTopic("Vargath", "@D@He glances toward the audience chamber. "
        "@S@'He has a loud voice and a short temper. You will do "
        "well not to confuse either with an invitation.'");
    addResponse("first conversation", "Who commands the guards?",
        "@D@You ask about the watch.");
    addResponseTopic("first conversation", "Who commands the guards?",
        "the garrison");
    addResponse("first conversation", "Is Vargath always like this?",
        "@D@You ask about the mine-lord.");
    addResponseTopic("first conversation", "Is Vargath always like this?",
        "Vargath");
}
