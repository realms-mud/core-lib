//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Mother Abbet");
    short("Mother Abbet, head laundress");
    description("Mother Abbet runs the bleaching green and knows whose "
        "linen has gone missing.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/southern-rural/characters/mother-abbetConversation.c");
}
