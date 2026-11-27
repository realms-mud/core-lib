//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/linwaeth/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'I am Hesta Inaeus. The Stag "
        "has stood through more winters than I have, but that scorched "
        "beam is not going to mend itself.'");
    addTopic("black beam briefing", "@S@'The beam has shifted again. "
        "Johan can brace it, and Doran knows the old cellar below the "
        "dining room. There is something from my son's boyhood down "
        "there that should not be left to rot.'");
    addTopic("black beam accepted", "@D@You agree to help with the "
        "beam and the old cellar.");
    addTopicEvent("black beam accepted", "beginBlackBeam");
    addTopic("keep the knife", "@D@You decide to keep the knife and "
        "the old quarrel's names for yourself.");
    addTopicEvent("keep the knife", "keepKnife");
    addTopic("return the knife", "@D@You decide Hesta should have "
        "her family's keepsake back.");
    addTopicEvent("return the knife", "returnKnifeToHesta");
    addTopic("send the knife", "@D@You ask Cass to carry the knife "
        "and its list to Inaeus.");
    addTopicEvent("send the knife", "sendKnifeWithCass");
    addResponse("first conversation", "What is wrong with the beam?",
        "@S@'It is black from the old fire and creaks whenever the "
        "wind turns. Johan says he can brace it safely.'");
    addResponseTopic("first conversation", "What is wrong with the beam?",
        "black beam briefing");
    addResponse("black beam briefing", "I will help.",
        "@D@You offer to help Hesta settle the matter of the beam.");
    addResponseTopic("black beam briefing", "I will help.",
        "black beam accepted");
    addResponse("black beam briefing", "What was hidden below?",
        "@S@'A child-sized knife, if my memory is right. It belonged "
        "to a foolish feud my boy should have outgrown.'");
    addResponse("black beam briefing", "What should happen to it?",
        "@S@'That is for you to decide. I can keep it here, or Cass "
        "can take it to her brother.'");
}
