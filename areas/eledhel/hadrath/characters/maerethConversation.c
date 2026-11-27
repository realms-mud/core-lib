//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Maereth rests a hand on the "
        "barley sheaf. @S@'Barley does not wait for patrols, and patrols "
        "do not wait for barley.'");
    addTopic("the harvest", "@S@'If the riders are called during "
        "harvest, my son takes the field alone. That is how the wet crop "
        "started.'");
    addResponse("first conversation", "Who works the north fields?",
        "@S@'My family, and the Fenwicks when their tenure allows.'");
    addResponseTopic("first conversation", "Who works the north fields?",
        "the harvest");
}
