//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Old Skipper noses toward "
        "Beryn's fish baskets, then watches you with his good eye.");
    addTopic("fish baskets", "@D@Old Skipper hooks a fish from Beryn's "
        "basket while she looks toward a customer. He ducks below the "
        "quay rail with his prize.");
    addTopic("wat trail", "@D@Old Skipper pads inland from the quay. "
        "His pawprints meet a runner's bootprints beside the public "
        "drain access. The trail leads toward the outfall rooms, not "
        "through the barred gate.");
    addTopicEvent("wat trail", "beginWatRescue");
    addResponse("first conversation", "Why do you keep watching Beryn's "
        "fish baskets?", "@D@Old Skipper flicks his tail.");
    addResponseTopic("first conversation",
        "Why do you keep watching Beryn's fish baskets?", "fish baskets");
    addResponse("first conversation",
        "Follow Old Skipper's pawprints toward the drains.",
        "@D@Old Skipper turns inland along the public quay.");
    addResponseTopic("first conversation",
        "Follow Old Skipper's pawprints toward the drains.", "wat trail");
}
