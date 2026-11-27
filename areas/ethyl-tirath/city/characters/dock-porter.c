//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Halwen");
    short("Halwen, a dock porter");
    description("Halwen braces a handcart with one foot while checking "
        "the knots on a load of barrels.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("merchant", 4);
    addConversation(
        "/areas/ethyl-tirath/city/characters/dock-porterConversation.c");
}
