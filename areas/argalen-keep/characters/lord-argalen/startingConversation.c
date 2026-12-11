//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Lord Argalen sets aside the "
        "maps on his study table and gives you his full attention. "
        "@S@'There is no shortage of reports from the roads. I would "
        "rather wait for a careful account than make a decision from "
        "rumor.'");
    addTopic("basil report", "@D@Lord Argalen opens the letter and "
        "points to the route marks. @S@'Basil has measured the forest "
        "waystations, the watch's coverage, and what the town can spare. "
        "He has made no claim on Minlach's stores or people. Go and meet "
        "him before anyone decides what the road requires.'");
    addTopic("dispatch", "@D@Lord Argalen folds the letter and looks "
        "back to you. @S@'Take the northern route to Minlach and speak "
        "with Basil at the watch yard. Bring me the town's own view as "
        "well as his report.'");
    addTopic("keep lessons", "@D@Lord Argalen gestures toward the maps "
        "and ledgers. @S@'If you wish, I can point you through the "
        "domain, research, trade, vehicles, and troop systems that are "
        "already available. These lessons will not provide you with "
        "materials, money, research, or troops.'");
    addTopicEvent("keep lessons", "beginKeepTutorial");
    addTopic("manage keep", "@D@Lord Argalen gestures toward the "
        "ledgers on his study table. @S@'The Keep's affairs are yours "
        "to direct. The seneschal's records are ready.'");
    addTopic("keep lessons status", "@D@Lord Argalen reviews the current "
        "lesson in your journal. @S@'Continue with the action it names. "
        "Some warfare is not yet available, and I will not pretend "
        "otherwise.'");
    addTopicEvent("keep lessons status", "resumeKeepTutorial");
    addTopic("crafting lessons", "@D@Lord Argalen pulls a small "
        "woodworking guide from the shelf. @S@'I can introduce you to "
        "wood research, harvesting, and the ordinary crafting process. "
        "The lesson will not supply materials or bypass recipe "
        "requirements.'");
    addTopicEvent("crafting lessons", "beginCraftingTutorial");
    addTopic("crafting lessons status", "@D@Lord Argalen checks your "
        "crafting notes. @S@'Continue with the step recorded in your "
        "journal. The normal research, harvest, and recipe requirements "
        "remain in force.'");
    addTopicEvent("crafting lessons status", "resumeCraftingTutorial");

    addResponse("first conversation", "What did Basil report?",
        "@D@You ask about the letter from Minlach.");
    addResponsePrerequisite("first conversation", "What did Basil report?",
        ([
            "/areas/tol-dhurath/state-machine/tol-dhurath-quest.c":([
                "type":"quest"
            ])
        ]));
    addResponseTopic("first conversation", "What did Basil report?",
        "basil report");
    addResponse("basil report", "I will go to Minlach and meet Basil.",
        "@D@You agree to hear the surveyor's findings in person.");
    addResponseTopic("basil report",
        "I will go to Minlach and meet Basil.", "dispatch");
    addResponse("first conversation",
        "Can you show me how to manage the Keep?",
        "@D@You ask Lord Argalen for an introduction to the practical "
        "systems available to the holding.");
    addResponseTopic("first conversation",
        "Can you show me how to manage the Keep?", "keep lessons");
    addResponse("first conversation",
        "I would like to manage Argalen Keep.",
        "@D@You ask Lord Argalen to open the Keep's ordinary management "
        "records.");
    addResponseTopic("first conversation",
        "I would like to manage Argalen Keep.", "manage keep");
    addResponseEvent("first conversation",
        "I would like to manage Argalen Keep.", "openKeepDomainManagement");
    addResponse("first conversation", "How do I continue the Keep lessons?",
        "@D@You ask Lord Argalen to review your current lesson.");
    addResponseTopic("first conversation",
        "How do I continue the Keep lessons?", "keep lessons status");
    addResponse("first conversation",
        "Can you teach me how to craft with wood?",
        "@D@You ask Lord Argalen for an introduction to practical "
        "woodworking.");
    addResponseTopic("first conversation",
        "Can you teach me how to craft with wood?", "crafting lessons");
    addResponse("first conversation",
        "How do I continue the crafting lessons?",
        "@D@You ask Lord Argalen to review your current crafting lesson.");
    addResponseTopic("first conversation",
        "How do I continue the crafting lessons?", "crafting lessons status");
}
