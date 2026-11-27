//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Gwilwen brushes a tuft of wool "
        "from her sleeve. @S@'The commons are shared; the gates must "
        "be counted as carefully as the sheep.'");
    addTopic("the flocks", "@S@'The southern fold and the old road are "
        "both open pasture. I count the bands at the water, not at every "
        "fence.'");
    addTopic("the broken cart", "@S@'Naethwen's cart stopped at the "
        "bridge. She unhitched the team before the wheel failed; nobody "
        "was carried off.'");
    addResponse("first conversation", "Is a flock missing?",
        "@S@'No. The count was written twice on the market slate. Check "
        "the cart and ask Naethwen before blaming a neighbor.'");
    addResponseTopic("first conversation", "Is a flock missing?",
        "the broken cart");
}
