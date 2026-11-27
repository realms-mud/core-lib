//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Melleth inclines her head and "
        "indicates the plain gallery. @S@'The hall is open to visitors. "
        "The memorial is north; the drawing room lies beyond the eastern "
        "passage. Please leave the household papers where they are.'");
    addTopic("the journal", "@S@'Cuilornir the First's journal is kept "
        "in the drawing room, beneath its silk cloth. It is not a ledger "
        "for visitors to handle.'");
    addTopic("the memorial", "@D@Her voice softens. @S@'The names are "
        "kept in the north alcove. Candles are there for anyone who "
        "wants a moment of quiet.'");
    addTopic("the planning room", "@S@'The maps show the estate and "
        "the wider kingdom. The table is used for roads, stores, and "
        "the household's ordinary business, not an active campaign.'");
    addResponse("first conversation", "Where is the journal?",
        "@S@'In the drawing room, on the oak desk under a silken cover. "
        "Please ask before lifting it.'");
    addResponseTopic("first conversation", "Where is the journal?",
        "the journal");
    addResponse("first conversation", "What is in the north alcove?",
        "@D@Melleth turns toward the quiet gallery. "
        "@S@'The household memorial. There is no need to speak there.'");
    addResponseTopic("first conversation", "What is in the north alcove?",
        "the memorial");
    addResponse("first conversation", "May I see the planning room?",
        "@S@'It is the southern room off the gallery. The map table is "
        "for reference; please do not move its markers.'");
    addResponseTopic("first conversation", "May I see the planning room?",
        "the planning room");
}
