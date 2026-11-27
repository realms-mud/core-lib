//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Naethwen checks the broken cart's "
        "harness and wheel hub. @S@'I stopped to lift a lamb clear of "
        "the runnel. The axle gave way after I unhitched.'");
    addTopic("the cart", "@S@'The harness is whole and set aside. A "
        "side slat is missing because I used it as a bridge for the lamb. "
        "Follow the small hoofprints back to the pasture.'");
    addTopic("the market count", "@S@'Gwilwen wrote my load twice when "
        "the slate was copied. The bales are at the Llenadur wool shed, "
        "not stolen from the road.'");
    addResponse("first conversation", "Was the wool taken?",
        "@S@'No. The duplicate mark made the market count look short. "
        "Gwilwen can correct the slate when she returns.'");
    addResponseTopic("first conversation", "Was the wool taken?",
        "the market count");
}
