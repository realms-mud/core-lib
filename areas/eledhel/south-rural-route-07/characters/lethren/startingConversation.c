//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Lethren marks a short line on "
        "her tally slate. @S@'I count the mill sacks before they go "
        "over the ford.'");
    addTopic("the missing sacks", "@S@'Two sacks were short on the "
        "last return. One turned up by the road. I want evidence "
        "before anyone calls the rest theft.'");
    addTopic("the cart", "@S@'There is a broken cart west of the "
        "Dhorlen turn. Look at its wheel hub and the harness before "
        "you decide what happened.'");
    addTopic("the tracks", "@S@'The hoofprints double back toward "
        "the mill. One sack turned up east of the cart, but we have "
        "not found the other. Check the marks before blaming anyone.'");
    addTopic("the ford", "@S@'Nereth knows the crossing best. When "
        "the water runs high, we wait instead of risking another "
        "load.'");
    addResponse("first conversation", "What happened to the mill sacks?",
        "@S@'Two were short after the last crossing. One sack has "
        "turned up; I would rather follow the evidence than blame "
        "a neighbor.'");
    addResponseTopic("first conversation",
        "What happened to the mill sacks?", "the missing sacks");
    addResponse("first conversation", "Where should I look?",
        "@S@'Start west along the road, at the broken cart and the "
        "muddy hoofprints.'");
    addResponseTopic("first conversation", "Where should I look?",
        "the cart");
    addResponse("first conversation", "Could they have been stolen?",
        "@S@'Perhaps, but the cart failed and its trail returns "
        "toward the ford. One sack is back. Check the marks before "
        "you accuse anyone.'");
    addResponseTopic("first conversation",
        "Could they have been stolen?", "the tracks");
}
