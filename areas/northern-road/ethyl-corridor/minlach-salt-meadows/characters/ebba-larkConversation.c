//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Ebba holds the oilcloth book "
        "against the wind. @S@'Three chimneys, four days, eleven sacks. "
        "Salt does not breed, does it?'");
    addTopic("tally briefing", "@S@'The smoke count and the crown tally "
        "do not agree. I need evidence from the dike, not a guess about "
        "the Hasks.'");
    addTopic("investigation accepted", "@D@Ebba points toward the "
        "causeway. @S@'Count the chimneys at dusk, then follow the "
        "loaded cart ruts. Keep any seal intact.'");
    addTopicEvent("investigation accepted", "minlachBeginLowRoad");
    addTopic("evidence found", "@D@Ebba studies the broken seal. "
        "@S@'That mark is false. What happens next is your choice.'");
    addTopicEvent("evidence found", "recordLowRoadSeals");
    addTopic("reported outcome", "@S@'I will file the evidence and "
        "summon the proper witnesses. No one is fined on smoke alone.'");
    addTopicEvent("reported outcome", "reportLowRoadSeals");
    addTopic("warned outcome", "@S@'Wenna will have time to account "
        "for the duty before I open a formal case.'");
    addTopicEvent("warned outcome", "warnWennaHask");
    addTopic("northbound outcome", "@D@Ebba wraps the spare seal in "
        "cloth. @S@'Take it north, and do not let the mark be copied.'");
    addTopicEvent("northbound outcome", "carryLowRoadSealNorth");
    addResponse("first conversation", "Why are you counting chimneys?",
        "@D@You ask about the missing salt.");
    addResponseTopic("first conversation", "Why are you counting chimneys?",
        "tally briefing");
    addResponse("tally briefing", "I will follow the cart ruts.",
        "@D@You agree to investigate the tally and the dike.");
    addResponseTopic("tally briefing", "I will follow the cart ruts.",
        "investigation accepted");
    addResponse("first conversation", "I found forged cargo seals.",
        "@D@You show Ebba the marks from the sea-dike store.");
    addResponsePrerequisite("first conversation",
        "I found forged cargo seals.", ([
            "low road":([
                "type":"quest state",
                "state key":"/areas/northern-road/ethyl-corridor/"
                    "minlach-salt-meadows/quests/the-tally-and-the-smoke.c",
                "value":"started"
            ])
        ]));
    addResponseTopic("first conversation", "I found forged cargo seals.",
        "evidence found");
    addResponse("evidence found", "Report the seals and tally.",
        "@D@You ask Ebba to file a formal report.");
    addResponseTopic("evidence found", "Report the seals and tally.",
        "reported outcome");
    addResponse("evidence found", "Warn Wenna before filing.",
        "@D@You ask Ebba to give Wenna a chance to make good the duty.");
    addResponseTopic("evidence found", "Warn Wenna before filing.",
        "warned outcome");
    addResponse("evidence found", "Carry a seal north as evidence.",
        "@D@You ask to take one seal to the marsh watch.");
    addResponseTopic("evidence found", "Carry a seal north as evidence.",
        "northbound outcome");
}
