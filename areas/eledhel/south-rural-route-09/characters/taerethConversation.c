//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Taereth rests beside the old "
        "shelter, watching the wheel ruts in the road. @S@'The track "
        "is safe; the trouble is a stone set at the wrong angle.'");
    addTopic("the road", "@S@'The Hadrath patrols keep to the King's "
        "Road. We report washed culverts and misplaced markers, not "
        "every fox that crosses a field.'");
    addTopic("the boundary stone", "@S@'Saerwen is checking it. The "
        "scrape marks point to a slow tilt, not a cart hook or a pry bar.'");
    addResponse("first conversation", "Has anyone gone missing?",
        "@S@'No. The cart driver took the longer loop to avoid the wet "
        "ground and has already reached the keep road.'");
    addResponseTopic("first conversation", "Has anyone gone missing?",
        "the boundary stone");
}
