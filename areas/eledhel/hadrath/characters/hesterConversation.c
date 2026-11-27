//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Hester counts sacks in the "
        "armory stores. @S@'Hungry riders don't ride. I kept them riding.'");
    addTopic("the wages", "@S@'The silver did not come. I have made "
        "the stores stretch farther than they should.'");
    addResponse("first conversation", "Are the stores short?",
        "@S@'The riders have food. Ask Thalen why the account is late.'");
    addResponseTopic("first conversation", "Are the stores short?",
        "the wages");
}
