//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Maira checks the sky before she "
        "answers. @S@'The road is sound, and the landing is calm. If "
        "you mean to go down to the reef, read the tide board first.'");
    addTopic("the watch", "@S@'We keep the lantern for fog and hard "
        "weather. A clear signal warns boats off the outer stones; a "
        "closed shutter means the channel is safe enough to enter.'");
    addTopic("the reef", "@S@'The eastern shelf is passable only at "
        "the ebb. Follow the white stones down, then come back before "
        "the foam reaches the lower mark.'");
    addTopic("the waystop", "@S@'The landing folk share their store "
        "and hearth. Sella keeps the road ledger in the common room, "
        "and Nael knows when the boats will return.'");
    addResponse("first conversation", "Is the coast safe?",
        "@D@Maira points at the tide board. @S@'Safe for which "
        "direction? Read the mark and do not hurry the return.'");
    addResponseTopic("first conversation", "Is the coast safe?",
        "the reef");
    addResponse("first conversation", "What does the lantern mean?",
        "@D@She rests a hand on the shutter. @S@'Open it only when "
        "the sea needs warning. We do not signal for decoration.'");
    addResponseTopic("first conversation", "What does the lantern mean?",
        "the watch");
}
