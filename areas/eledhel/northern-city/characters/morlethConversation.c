//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Morleth turns from his jars, "
        "then smiles as though he has just remembered a pleasant "
        "thing. @S@'Ah, there you are. Or someone very like you; "
        "I dreamt of a visitor at the door last night. Sit, if you "
        "please. The kettle has been expecting company.'");
    addTopic("herb safety", "@S@'I once mistook a plant by its smell, "
        "many years ago, and learned to be less proud of my nose. "
        "Let me show you what is safe, and what must be left alone.'");
    addTopic("herb stocks", "@S@'The shelves change with the season, "
        "and I have never been clever enough to persuade spring to "
        "arrive early. If you need a remedy, we shall see what the "
        "garden can spare.'");

    addResponse("first conversation", "Can you help me choose a remedy?",
        "@S@'Tell me what troubles you, and we shall see. I am only "
        "an old man with jars and a rather untidy garden, but those "
        "have helped people before.'");
    addResponseTopic("first conversation",
        "Can you help me choose a remedy?", "herb safety");
    addResponse("first conversation", "Do you always have the same herbs?",
        "@D@He gestures toward the drying rack and jars.");
    addResponseTopic("first conversation",
        "Do you always have the same herbs?", "herb stocks");
    addResponse("herb stocks", "Can I gather the plants myself?",
        "@S@'Only if you know them well. Leave enough for the patch "
        "to seed again, please. And if you cannot name a plant, do "
        "not ask your skin to discover it for you.'");
    addResponseTopic("herb stocks", "Can I gather the plants myself?",
        "herb safety");
    addResponse("first conversation", "I cannot afford a remedy.",
        "@S@'Then take what you need and pay me when you are able. "
        "The garden has fed me for years; it can help a neighbor too.'");
    addResponseTopic("first conversation",
        "I cannot afford a remedy.", "herb stocks");
}
