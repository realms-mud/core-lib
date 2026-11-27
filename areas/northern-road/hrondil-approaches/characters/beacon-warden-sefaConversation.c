//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Sefa watches the northern "
        "ridge before she turns to you. @S@'I keep the Tor Beacon "
        "swept, not lit. My father lit it twice: once for a ship, "
        "once for a wedding.'");
    addTopic("beacon briefing", "@S@'The old mirror bracket is "
        "rusted, and the cistern is dry. Look closely before you "
        "tell anyone what the beacon can still do.'");
    addTopic("the road north", "@D@Sefa looks from you to Galadhel "
        "and Halgaladh. @S@'When the fog comes, keep to the white "
        "stones. Friends who watch one another as carefully as the "
        "road will find their way through it.'");
    addTopic("beacon accepted", "@D@Sefa points to the platform "
        "above the road. @S@'Check the bracket and the old sightline. "
        "A careful answer is worth more than a bright guess.'");
    addTopicEvent("beacon accepted", "beginTorBeacon");
    addTopic("beacon findings", "@D@Sefa listens without interrupting. "
        "@S@'So the bracket is spent, but the platform is sound. "
        "Tell Basil what you found, or give this old place one quiet "
        "light. No one will mistake it for a royal alarm.'");
    addTopic("beacon recorded", "@S@'Then Basil will have the truth "
        "in his survey. That is a better service than pretending the "
        "whole line can be mended by one person.'");
    addTopicEvent("beacon recorded", "recordBeaconForBasil");
    addTopic("beacon lit", "@D@Sefa shields a taper from the wind. "
        "@S@'There. One last light for the old platform. No answer "
        "comes from the north, and that is an answer too.'");
    addTopicEvent("beacon lit", "lightBeaconForSefa");

    addResponse("first conversation", "What is the Tor Beacon?",
        "@D@You ask about the rusted frame above the road.");
    addResponseTopic("first conversation",
        "What is the Tor Beacon?", "beacon briefing");
    addResponse("first conversation", "How do you mark the road?",
        "@D@You ask how travelers find their way when fog hides the tors.");
    addResponseTopic("first conversation",
        "How do you mark the road?", "the road north");
    addResponse("beacon briefing", "I will inspect it carefully.",
        "@D@You agree to examine the mirror bracket and sightline.");
    addResponseTopic("beacon briefing",
        "I will inspect it carefully.", "beacon accepted");
    addResponse("first conversation", "I inspected the old bracket.",
        "@D@You report what the rust and empty socket show.");
    addResponsePrerequisite("first conversation",
        "I inspected the old bracket.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/hrondil-approaches/"
                    "quests/tor-beacon.c",
                "value":"beacon checked"
            ])
        ]));
    addResponseTopic("first conversation",
        "I inspected the old bracket.", "beacon findings");
    addResponse("beacon findings", "Record my finding for Basil.",
        "@D@You choose to give Basil an accurate note for the road survey.");
    addResponseTopic("beacon findings",
        "Record my finding for Basil.", "beacon recorded");
    addResponse("beacon findings", "Light the beacon once for you.",
        "@D@You offer Sefa one last light on the old platform.");
    addResponseTopic("beacon findings",
        "Light the beacon once for you.", "beacon lit");
}
