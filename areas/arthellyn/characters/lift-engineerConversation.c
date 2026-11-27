//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Corven checks a pin against the "
        "gauge on his bench. @S@'The cage is sound. Let it settle at a "
        "landing before stepping aboard, and leave the counterweight "
        "rail to me.'");
    addTopic("the lift", "@S@'It runs from this dock shaft to the upper "
        "cliff platform. The middle of the rise is cold with waterfall "
        "mist, even on a clear day.'");
    addTopic("the machinery", "@D@He taps the drawn marks on the "
        "counterweight ledger. @S@'Pins, rope, guides, and brake. "
        "If one mark is out, the cage stays put until I check it.'");
    addTopic("inspection accepted", "@D@Corven hands you a chalk stub. "
        "@S@'Check the counterweight mark, the guide rail, and the "
        "brook below the falls. Do not open any locked waterworks.'");
    addTopicEvent("inspection accepted", "beginLiftPinRepair");
    addTopic("repair choices", "@S@'The pin is worn, and the grit is "
        "from the brook's silt seam. I can replace the pin and clear "
        "the rail now, or fit the pin and leave the rail for later.'");
    addTopicEvent("repair choices", "prepareRepair");
    addTopic("flush and replace", "@D@You help Corven clear the rail "
        "and seat a sound replacement pin. The cage settles evenly.");
    addTopicEvent("flush and replace", "flushAndReplace");
    addTopic("replace pin only", "@D@Corven fits a sound pin, but the "
        "grit remains in the rail. The lift moves again with a warning "
        "to inspect it before the season turns.");
    addTopicEvent("replace pin only", "replacePinOnly");
    addResponse("first conversation", "How does the lift work?",
        "@S@'The cage and counterweight share the shaft. The mechanism "
        "does the lifting; you do not need to touch the ropes.'");
    addResponseTopic("first conversation", "How does the lift work?",
        "the lift");
    addResponse("first conversation", "Can you repair the lift?",
        "@D@Corven closes the tool roll. @S@'Routine inspection is my "
        "work. If you have found a fault, point it out and keep clear "
        "of the shaft until I have checked it.'");
    addResponseTopic("first conversation", "Can you repair the lift?",
        "the machinery");
    addResponse("the machinery", "I will inspect those points.",
        "@D@You take the chalk and agree to inspect the lift route.");
    addResponseTopic("the machinery", "I will inspect those points.",
        "inspection accepted");
    addResponse("the lift", "Where is the upper landing?",
        "@S@'Follow the cliff walk west from the platform. The keep "
        "forecourt is the first broad turning place.'");
    addResponse("first conversation", "I have finished the inspection.",
        "@D@You report the counterweight, rail, and matching silt seam.");
    addResponsePrerequisite("first conversation",
        "I have finished the inspection.", ([
            "local assignment":([
                "type":"quest state",
                "state key":"/areas/arthellyn/quests/lifts-last-pin.c",
                "value":"source checked"
            ])
        ]));
    addResponseTopic("first conversation",
        "I have finished the inspection.", "repair choices");
    addResponse("repair choices", "Clear the rail and replace the pin.",
        "@D@Corven makes ready the pin and cleaning tools.");
    addResponseTopic("repair choices", "Clear the rail and replace the pin.",
        "flush and replace");
    addResponse("repair choices", "Replace the pin and leave the grit.",
        "@D@Corven fits the pin, noting that the rail still needs work.");
    addResponseTopic("repair choices", "Replace the pin and leave the grit.",
        "replace pin only");
}
