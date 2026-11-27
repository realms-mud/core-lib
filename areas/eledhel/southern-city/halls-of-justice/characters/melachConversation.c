//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

private string QuestPath =
    "/areas/eledhel/southern-city/halls-of-justice/quests/"
    "broken-wheel.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Melach regards you from beneath "
        "the dark folds of his robe. @S@'Speak plainly. Justice has "
        "little use for performance.'");
    addTopic("the hall", "@S@'This house serves the law, not the "
        "ambition of any one ruler. The records must remain honest, "
        "even when honesty is dangerous.'");
    addTopic("judgment", "@S@'A judgment must rest on evidence and "
        "careful thought. Anger may point toward a wrong, but it "
        "cannot decide the answer.'");
    addTopic("advice", "@D@Melach's voice lowers. @S@'Do not let "
        "opposition make you into the thing you oppose. A just cause "
        "does not excuse cruelty.'");

    addResponse("first conversation", "What is this place?",
        "@S@'The Halls of Justice. Here, petitions are heard and "
        "the city's judgments are recorded.'");
    addResponseTopic("first conversation", "What is this place?",
        "the hall");
    addResponse("first conversation", "How should a judge decide?",
        "@S@'By evidence, restraint, and a willingness to hear "
        "what is inconvenient.'");
    addResponseTopic("first conversation",
        "How should a judge decide?", "judgment");
    addResponse("judgment", "What if the cause is righteous?",
        "@S@'Then take care that your means remain righteous too.'");
    addResponseTopic("judgment", "What if the cause is righteous?",
        "advice");
    addTopic("wheel findings", "@S@'The evidence separates the "
        "failed spoke from the damaged cargo. Choose a remedy that "
        "does not presume guilt.'");
    addTopic("repair ordered", "@S@'Halwen will repair the wheel "
        "without charging Tobin damages. The cargo claim remains "
        "open to its own evidence.'");
    addTopicEvent("repair ordered", "orderRepairWithoutDamages");
    addTopic("shared costs agreed", "@S@'Both parties will share "
        "the repair cost. The decision records the wheel evidence "
        "without deciding the cargo claim.'");
    addTopicEvent("shared costs agreed", "settleSharedCosts");
    addResponse("first conversation", "I have the wheel findings.",
        "@D@You present the broken spoke and Halwen's verified mark.");
    addResponsePrerequisite("first conversation",
        "I have the wheel findings.", ([
            "local assignment":([
                "type":"quest state",
                "state key":QuestPath,
                "value":"ready"
            ])
        ]));
    addResponseTopic("first conversation", "I have the wheel findings.",
        "wheel findings");
    addResponse("wheel findings", "Order repair without damages.",
        "@D@You recommend repairing the cart without charging damages.");
    addResponseTopic("wheel findings", "Order repair without damages.",
        "repair ordered");
    addResponse("wheel findings", "Share the repair costs.",
        "@D@You recommend that both parties share the repair cost.");
    addResponseTopic("wheel findings", "Share the repair costs.",
        "shared costs agreed");
}
