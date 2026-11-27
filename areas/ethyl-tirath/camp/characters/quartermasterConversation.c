//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Rethan turns a crate label "
        "toward the light. @S@'If you need a tent or a direction, ask. "
        "If you need a signature, wait until I finish counting.'");
    addTopic("stores", "@S@'Food, lamp oil, harness repair, spare "
        "arrow shafts. The stores are ordinary on purpose. A camp "
        "that knows its own inventory wastes less time.'");
    addTopic("fifth division", "@S@'The roster names General Thoron "
        "as commander of the Fifth. Tasarinan is listed as the XO. "
        "Their dispatches go through the command tent, not this crate "
        "ledger.'");
    addTopic("command tent", "@S@'That table belonged to Lord Aredec's "
        "field command. It still serves the division when officers "
        "need the map laid out. No one here mistakes the table for "
        "the commander.'");
    addResponse("first conversation", "What does the camp keep?",
        "@D@Rethan taps the ledger with a blunt pencil.");
    addResponseTopic("first conversation", "What does the camp keep?",
        "stores");
    addResponse("first conversation", "Who commands the division?",
        "@D@He points toward the tent at the center of camp.");
    addResponseTopic("first conversation", "Who commands the division?",
        "fifth division");
    addResponse("fifth division", "Is that tent still in use?",
        "@D@Rethan closes the ledger and nods toward the central green.");
    addResponseTopic("fifth division", "Is that tent still in use?",
        "command tent");
}
