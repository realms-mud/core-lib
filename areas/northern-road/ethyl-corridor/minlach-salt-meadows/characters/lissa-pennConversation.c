//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'Ragtail only takes what is "
        "left out. That is not stealing, that is tidying.'");
    addTopic("rag-tail", "@D@Lissa shields a scrap of fish from the "
        "wind. @S@'Joss says the fox takes his nets. I think the "
        "nets were old before the fox found them.'");
    addResponse("first conversation", "Who is Ragtail?",
        "@D@You ask about the fox.");
    addResponseTopic("first conversation", "Who is Ragtail?", "rag-tail");
}
