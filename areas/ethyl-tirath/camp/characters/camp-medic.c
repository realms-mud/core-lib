//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Lethiel");
    short("Lethiel, an Aegis camp medic");
    description("Lethiel rinses a basin and folds clean cloth into "
        "even stacks.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("cleric of ilyrth", 5);
    addConversation(
        "/areas/ethyl-tirath/camp/characters/camp-medicConversation.c");
}
