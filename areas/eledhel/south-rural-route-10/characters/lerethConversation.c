//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Lereth compares two wool tallies "
        "with the distances carved into the road stone. @S@'A duplicate "
        "line is easier to find than a thief.'");
    addTopic("the market count", "@S@'The same six bales were entered "
        "on both sides of the slate. They are at the common shed and "
        "the two counts should be made one.'");
    addTopic("the road stone", "@S@'This marker points to the Llenadur "
        "folds. The common is shared; no one house owns this road or "
        "the wool shed.'");
    addResponse("first conversation", "Were the bales stolen?",
        "@S@'No. Naethwen stopped at the bridge to help an animal and "
        "the slate was copied twice at market.'");
    addResponseTopic("first conversation", "Were the bales stolen?",
        "the market count");
}
