//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Rethan");
    short("Rethan, an Aegis quartermaster");
    description("Rethan checks every mark on a crate before he lets it "
        "past the stores.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("aegis guard", 6);
    addConversation(
        "/areas/ethyl-tirath/camp/characters/quartermasterConversation.c");
}
