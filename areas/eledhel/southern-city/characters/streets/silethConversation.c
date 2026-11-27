//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Sileth shields the oil flask "
        "from the crowd. @S@'The lamps in the temple must stay lit.'");
    addTopic("temple lamps", "@S@'We replace the wicks after the last "
        "service and store the oil away from the brazier.'");
    addTopic("harbor lamps", "@S@'The harbor lamps are Irielle's "
        "round. We race to have every one lit before the watch changes.'");
    addResponse("first conversation", "What is the oil for?",
        "@D@She checks the stopper.");
    addResponseTopic("first conversation", "What is the oil for?",
        "temple lamps");
    addResponse("first conversation", "Who tends the harbor lamps?",
        "@D@Sileth smiles and reaches for another wick.");
    addResponseTopic("first conversation", "Who tends the harbor lamps?",
        "harbor lamps");
}
