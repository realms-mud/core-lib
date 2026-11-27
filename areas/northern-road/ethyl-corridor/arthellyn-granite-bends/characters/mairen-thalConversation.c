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
