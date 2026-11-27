//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Tessaly holds a folded notice "
        "in both hands. @S@'Thirty years inside this wall, and now one "
        "line of ink says I never belonged here.'");
    addTopic("the Wall Roll", "@S@'My husband's name was there. Mine "
        "was beside it until he died, and then someone copied me out.'");
    addTopic("appeal accepted", "@D@She takes a steadying breath. "
        "@S@'If you can follow the entry and the old letter, I will "
        "let the registrar hear the whole matter.'");
    addTopicEvent("appeal accepted", "centralCityBeginRoll");
    addResponse("first conversation", "What happened to your house?",
        "@D@You ask about the notice.");
    addResponseTopic("first conversation", "What happened to your house?",
        "the Wall Roll");
    addResponse("the Wall Roll", "I will look into the record.",
        "@D@Tessaly gives you the copy of the removal notice.");
    addResponseTopic("the Wall Roll", "I will look into the record.",
        "appeal accepted");
}
