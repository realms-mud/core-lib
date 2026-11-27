//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'I can turn a blank better than "
        "the ones they've got. Nobody asks the stable boy.'");
    addTopic("ironwood blanks", "@D@You bring the ironwood blanks from "
        "the armory. Davy checks the grain before taking them to his lathe.");
    addTopicEvent("ironwood blanks", "bringIronwoodBlanks");
    addTopic("practice swords turned", "@D@Davy finishes the practice "
        "swords and lays them in a neat row.");
    addTopicEvent("practice swords turned", "turnPracticeSwords");
    addResponse("first conversation", "Did you work with wood before?",
        "@S@'Sion Turner taught me to read a knot before I touched a "
        "blade. I still remember the feel of the lathe.'");
    addResponse("first conversation", "Could you turn practice swords?",
        "@S@'If Corin can get the blanks, I can make the swords.'");
    addResponseTopic("first conversation", "Could you turn practice swords?",
        "ironwood blanks");
}
