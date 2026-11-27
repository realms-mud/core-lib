//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Dorin sets down a narrow plank "
        "and looks over your boots. @S@'If you came for a repair, show "
        "me the damage. If you came for the reef, ask Maira first.'");
    addTopic("boat repairs", "@S@'A hull must flex without opening. "
        "I replace split ribs, drive oakum into the seams, and seal the "
        "planks with pitch. Nothing here is rushed before a crossing.'");
    addTopic("the landing", "@S@'The ramp is safe at any tide, but the "
        "outer shelf is not. Nael will tell you when the skiffs leave; "
        "Maira marks the warning lantern.'");
    addTopic("the waystop", "@S@'Sella keeps a warm room and a spare "
        "blanket for anyone delayed by weather. The stable is dry, "
        "though the roof complains in a hard wind.'");
    addResponse("first conversation", "Can you repair a boat?",
        "@D@Dorin taps the plank with his mallet. @S@'A small hull, "
        "yes. Bring it to the cradle and tell me where it leaks.'");
    addResponseTopic("first conversation", "Can you repair a boat?",
        "boat repairs");
    addResponse("first conversation", "Is the reef passage open?",
        "@D@He points toward the watch path. @S@'Maira decides that. "
        "I mend boats; she keeps people from losing them.'");
    addResponseTopic("first conversation", "Is the reef passage open?",
        "the landing");
}
