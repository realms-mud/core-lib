//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Mairen checks the flag case "
        "against the view down the road. @S@'The household marks the "
        "bends with nautical flags. A storm split the lower pin, and "
        "the wagons below cannot see our signal.'");
    addTopic("signal briefing", "@S@'Please trace the signal before "
        "I move it. Read the slate, check the blind turn, and inspect "
        "the upper staff ring. I will not send a wagon through on a "
        "guess.'");
    addTopic("signal route", "@S@'The slate is west along the shelf; "
        "the lower turn is below it; the staff stands at the far end "
        "of the ledge.'");
    addTopic("assignment accepted", "@D@Mairen gives you room to "
        "study the old marks. @S@'Bring me the code, the view, and "
        "the state of the pin.'");
    addTopicEvent("assignment accepted", "beginBendSignalSurvey");
    addTopic("signal findings", "@S@'The old open signal is still "
        "valid. From the lower turn it is hidden, but the upper ring "
        "is sound. We can raise the flag there now, or keep the red "
        "warning up until the lower pin is replaced.'");
    addTopic("raise upper signal", "@D@Mairen secures the blue-and-white "
        "flag to the upper ring, where it is visible from the turn.");
    addTopicEvent("raise upper signal", "raiseUpperSignal");
    addTopic("hold traffic", "@D@Mairen leaves the red warning in place "
        "and marks the lower staff for repair.");
    addTopicEvent("hold traffic", "holdTraffic");
    addTopic("lower pin briefing", "@D@Mairen opens the signal case "
        "and points to the empty lower ring. @S@'The pin split for a "
        "reason. Find the broken half, match its paint to the quarry "
        "carts, and ask Ilsa what she saw. Then speak with Wenlo. "
        "Ferrin can forge a new pin from north-pass iron.'");
    addTopic("lower pin accepted", "@D@Mairen gives you a small "
        "evidence pouch. @S@'Bring me an account that can stand on "
        "its own. Do not send another cart under a guessed signal.'");
    addTopicEvent("lower pin accepted", "beginLowerPin");
    addTopic("lower pin findings", "@D@Mairen listens to the evidence. "
        "@S@'Wenlo can be reported for concealing the damage, persuaded "
        "to confess and pay for the new pin, or left to answer for it "
        "between the quarry and the staff.'");
    addTopic("report Wenlo", "@D@Mairen records the report. The quarry "
        "will lose a season of its contract, and Ilsa nods once.");
    addTopicEvent("report Wenlo", "reportWenlo");
    addTopic("keep secret", "@D@Mairen accepts the quiet repair and "
        "leaves the record blank. Across the quarry yard, Ilsa turns "
        "back to her stone.");
    addTopicEvent("keep secret", "keepSecret");
    addResponse("first conversation", "What happened to the signal?",
        "@D@You ask how the road became hard to read.");
    addResponseTopic("first conversation", "What happened to the signal?",
        "signal briefing");
    addResponse("signal briefing", "Where should I look?",
        "@D@Mairen points along the shelf and down to the lower turn.");
    addResponseTopic("signal briefing", "Where should I look?",
        "signal route");
    addResponse("signal briefing", "I will inspect the three markers.",
        "@D@You agree to make a careful survey.");
    addResponseTopic("signal briefing", "I will inspect the three markers.",
        "assignment accepted");
    addResponse("first conversation", "I have finished the signal survey.",
        "@D@You report the code, sightline, and damaged pin.");
    addResponsePrerequisite("first conversation",
        "I have finished the signal survey.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/"
                    "arthellyn-granite-bends/quests/bend-signal.c",
                "value":"ready"
            ])
        ]));
    addResponseTopic("first conversation",
        "I have finished the signal survey.", "signal findings");
    addResponse("first conversation",
        "The signal survey is complete; I will trace the lower pin.",
        "@D@You offer to learn why the pin split and see the staff "
        "properly repaired.");
    addResponsePrerequisite("first conversation",
        "The signal survey is complete; I will trace the lower pin.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/"
                    "arthellyn-granite-bends/quests/bend-signal.c",
                "value":"signal raised"
            ])
        ]));
    addResponseTopic("first conversation",
        "The signal survey is complete; I will trace the lower pin.",
        "lower pin briefing");
    addResponse("first conversation",
        "I held traffic; now I will trace the lower pin.",
        "@D@You offer to learn why the pin split and see the staff "
        "properly repaired.");
    addResponsePrerequisite("first conversation",
        "I held traffic; now I will trace the lower pin.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/"
                    "arthellyn-granite-bends/quests/bend-signal.c",
                "value":"traffic held"
            ])
        ]));
    addResponseTopic("first conversation",
        "I held traffic; now I will trace the lower pin.",
        "lower pin briefing");
    addResponse("lower pin briefing", "I will trace the lower pin.",
        "@D@You agree to find the split half, check its paint, and ask "
        "the quarry crew what happened.");
    addResponseTopic("lower pin briefing", "I will trace the lower pin.",
        "lower pin accepted");
    addResponse("first conversation", "I have confronted Wenlo.",
        "@D@You report that Wenlo has heard the evidence.");
    addResponsePrerequisite("first conversation",
        "I have confronted Wenlo.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/"
                    "arthellyn-granite-bends/quests/lower-pin.c",
                "value":"pin forged"
            ])
        ]));
    addResponseTopic("first conversation", "I have confronted Wenlo.",
        "lower pin findings");
    addResponse("lower pin findings", "Report Wenlo to the house.",
        "@D@You give Mairen the evidence and its source.");
    addResponseTopic("lower pin findings", "Report Wenlo to the house.",
        "report Wenlo");
    addResponse("lower pin findings", "Keep the matter between us.",
        "@D@You ask Mairen to close the repair without a report.");
    addResponseTopic("lower pin findings", "Keep the matter between us.",
        "keep secret");
    addResponse("signal findings", "Move the signal to the upper ring.",
        "@D@You recommend the clear sightline and a safe replacement "
        "position.");
    addResponseTopic("signal findings", "Move the signal to the upper ring.",
        "raise upper signal");
    addResponse("signal findings", "Keep traffic back until repairs.",
        "@D@You recommend leaving the red warning up until the lower "
        "pin is replaced.");
    addResponseTopic("signal findings", "Keep traffic back until repairs.",
        "hold traffic");
}
