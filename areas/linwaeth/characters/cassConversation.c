//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/linwaeth/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'My brother left for the capital "
        "years ago. I still write, though the answers take their time.'");
    addTopic("the old feud", "@S@'The knife was part of a game the boys "
        "played when they were small. I would rather send it to my brother "
        "than leave it in a dusty cellar.'");
}
