//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Annest");
    short("Annest Briar, herb-woman of the south lane");
    description("Annest tends comfrey and willow by her door and "
        "keeps watch on the dark track toward the old muster ground.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/hadrath/characters/annestConversation.c");
}
