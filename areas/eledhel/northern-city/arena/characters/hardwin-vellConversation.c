//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Hardwin checks a bout ledger "
        "against the names chalked beside the arena door. @S@'A fair "
        "contest needs a willing fighter and a clear way to stop.'");
    addTopic("arena ladder", "@S@'Four measured bouts, each entered by "
        "choice. No blades, no killing, and you may withdraw before "
        "any round. The Wall takes the final challenge only if you ask.'");
    addTopic("ladder accepted", "@D@Hardwin opens a fresh line in the "
        "ledger. @S@'Say when you are ready for each round. Nothing "
        "starts until you choose it.'");
    addTopicEvent("ladder accepted", "beginArenaLadder");
    addTopic("staff bout accepted", "@D@Hardwin waits for your signal "
        "before recording the first practice bout.");
    addTopicEvent("staff bout accepted", "takeStaffBout");
    addResponse("staff bout accepted", "I am ready for the spear bout.",
        "@D@Hardwin gestures to the next practice station.");
    addTopic("spear bout accepted", "@D@The marshal holds the practice "
        "spear at rest until you give the word.");
    addTopicEvent("spear bout accepted", "takeSpearBout");
    addResponse("spear bout accepted", "Tell me about Garth's offer.",
        "@D@Hardwin shows you a folded note.");
    addTopic("Garth's offer", "@D@Hardwin shows you a folded note. "
        "@S@'Garth tried to buy a loss. You can refuse, report him, "
        "or take the coin and leave the ladder.'");
    addTopicEvent("Garth's offer", "offerBribe");
    addTopic("bribe refused", "@D@You refuse Garth's offer. Hardwin "
        "writes the refusal beside the ledger entry.");
    addTopicEvent("bribe refused", "refuseBribe");
    addResponse("bribe refused", "I am ready for the swordsman bout.",
        "@D@Hardwin marks the refusal and calls the next practice fighter.");
    addTopic("bribe reported", "@D@You report Garth's offer to Hardwin, "
        "who seals the note for the city watch.");
    addTopicEvent("bribe reported", "reportBribe");
    addResponse("bribe reported", "I am ready for the swordsman bout.",
        "@D@Hardwin seals the note and calls the next practice fighter.");
    addTopic("bribe accepted", "@D@You accept the offered coin and "
        "withdraw from the honest ladder.");
    addTopicEvent("bribe accepted", "acceptBribe");
    addTopic("swordsman bout accepted", "@D@Hardwin checks your consent "
        "before the third practice bout.");
    addTopicEvent("swordsman bout accepted", "takeSwordsmanBout");
    addResponse("swordsman bout accepted",
        "I am ready for the flail bout.",
        "@D@The last ladder fighter waits for your signal.");
    addTopic("flail bout accepted", "@D@The last ladder fighter waits "
        "until you choose to enter.");
    addTopicEvent("flail bout accepted", "takeFlailBout");
    addResponse("flail bout accepted", "I will ask about the final bout.",
        "@D@Hardwin turns toward the champions' box.");
    addTopic("final bout offered", "@D@Hardwin turns to the champions' "
        "box. @S@'The ladder is done. Kesta will offer a friendly bout "
        "if you ask; you may also leave it here.'");
    addTopicEvent("final bout offered", "offerKestaBout");
    addResponse("first conversation", "What is the Arena Ladder?",
        "@D@You ask Hardwin about the bouts.");
    addResponse("arena ladder", "I want to join the ladder.",
        "@D@Hardwin turns to the open line in his ledger.");
    addResponse("ladder accepted", "I am ready for the first bout.",
        "@D@Hardwin waits for your signal.");
    addResponse("Garth's offer", "I refuse the bribe.",
        "@D@Hardwin records your refusal.");
    addResponse("Garth's offer", "I will report the offer.",
        "@D@Hardwin prepares a sealed report.");
    addResponse("Garth's offer", "I accept the coin and withdraw.",
        "@D@Hardwin closes the ledger.");
    addResponseTopic("staff bout accepted",
        "I am ready for the spear bout.", "spear bout accepted");
    addResponseTopic("spear bout accepted",
        "Tell me about Garth's offer.", "Garth's offer");
    addResponseTopic("bribe refused",
        "I am ready for the swordsman bout.", "swordsman bout accepted");
    addResponseTopic("bribe reported",
        "I am ready for the swordsman bout.", "swordsman bout accepted");
    addResponseTopic("swordsman bout accepted",
        "I am ready for the flail bout.", "flail bout accepted");
    addResponseTopic("flail bout accepted",
        "I will ask about the final bout.", "final bout offered");
    addResponseTopic("first conversation", "What is the Arena Ladder?",
        "arena ladder");
    addResponseTopic("arena ladder", "I want to join the ladder.",
        "ladder accepted");
    addResponseTopic("ladder accepted", "I am ready for the first bout.",
        "staff bout accepted");
    addResponseTopic("Garth's offer", "I refuse the bribe.",
        "bribe refused");
    addResponseTopic("Garth's offer", "I will report the offer.",
        "bribe reported");
    addResponseTopic("Garth's offer", "I accept the coin and withdraw.",
        "bribe accepted");
}
