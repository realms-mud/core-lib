//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Merrit tests a coil of rope "
        "with both hands. @S@'Tell me what the ship needs and when "
        "it sails.'");
    addTopic("ship stores", "@S@'Rope, canvas, tar, and fittings. "
        "I can put a crew's order together, but I will not sell a "
        "frayed line as sound.'");
    addTopic("Lirwen", "@S@'Lirwen is my sister. She knows every "
        "vessel that calls at this quay and remembers who needs "
        "a hand.'");

    addResponse("first conversation", "Can you check this line?",
        "@D@Merrit draws the rope through his hands and checks its "
        "fibers.");
    addResponseTopic("first conversation", "Can you check this line?",
        "ship stores");
    addResponse("ship stores", "Do you have family in the harbor?",
        "@S@'My sister Lirwen keeps her own watch. I keep this shop.'");
    addResponseTopic("ship stores", "Do you have family in the harbor?",
        "Lirwen");
}
