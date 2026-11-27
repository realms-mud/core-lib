//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Naven wipes her palm on "
        "her apron. @S@'These plots feed the roadside kitchens. "
        "The narrow ditch is kept clear so every holding gets "
        "its turn.'");
    addTopic("ditch water", "@S@'The old weir below the road "
        "sets the level. If a board slips, the orchard and beans "
        "both go dry.'");
    addTopic("water briefing", "@S@'The lower bean rows are drying "
        "while the orchard says its gate has stayed shut. I need "
        "someone to check the order and the banks before anyone "
        "accuses a neighbor.'");
    addTopic("water route", "@S@'Read the weir board east of the "
        "crofts, inspect the washed bank, then check the old press "
        "ledger in the orchard cellar.'");
    addTopic("water accepted", "@D@Naven marks the three places on "
        "a scrap of slate. @S@'Bring back what you find, not a guess.'");
    addTopicEvent("water accepted", "willowweirBeginWater");
    addTopic("water findings", "@S@'So the weir order was kept, the "
        "bank lost the flow, and the press gate was shut. We can "
        "repair the ditch together or post a temporary shared turn.'");
    addTopic("water repair agreed", "@D@Naven writes a work list "
        "beside the yard notice. @S@'The orchard crew will help shore "
        "the bank, and the crofts will supply the baskets and turf.'");
    addTopicEvent("water repair agreed", "repairCommonDitch");
    addTopic("water rotation posted", "@D@Naven pins a new schedule "
        "to the notice board. @S@'Each plot gets a shorter turn until "
        "the bank is firm enough to carry the old flow.'");
    addTopicEvent("water rotation posted", "setWaterRotation");
    addResponse("first conversation", "Why are the lower beds drying?",
        "@D@You ask about the change in water.");
    addResponseTopic("first conversation", "Why are the lower beds drying?",
        "water briefing");
    addResponse("water briefing", "Where should I look?",
        "@D@You ask for the places that can settle the account.");
    addResponseTopic("water briefing", "Where should I look?",
        "water route");
    addResponse("water route", "I will check the weir and both outlets.",
        "@D@You agree to inspect the board, bank, and press ledger.");
    addResponseTopic("water route",
        "I will check the weir and both outlets.", "water accepted");
    addResponse("water briefing", "I cannot take this on now.",
        "@D@Naven nods and leaves the route slate on the table.");
    addResponse("first conversation", "I traced the water turn.",
        "@D@You report the weir order, washed bank, and press ledger.");
    addResponsePrerequisite("first conversation",
        "I traced the water turn.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/willowweir/"
                    "quests/water-turn.c",
                "value":"ready"
            ])
        ]));
    addResponseTopic("first conversation", "I traced the water turn.",
        "water findings");
    addResponse("water findings", "Arrange a shared ditch repair.",
        "@D@You ask Naven to organize the repair with the orchard crew.");
    addResponseTopic("water findings", "Arrange a shared ditch repair.",
        "water repair agreed");
    addResponse("water findings", "Post a temporary water rotation.",
        "@D@You recommend shorter turns until the bank is repaired.");
    addResponseTopic("water findings", "Post a temporary water rotation.",
        "water rotation posted");
    addResponse("first conversation", "Where does the ditch lead?",
        "@D@She points toward the alder line.");
    addResponseTopic("first conversation",
        "Where does the ditch lead?", "ditch water");
}
