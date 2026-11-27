//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Ghost");
    short("Ghost, a grey remount stallion");
    description("The escaped stallion watches the wood-edge clearing "
        "with one ear turned toward the keep road.");
    addAlias("stallion");
    addAlias("grey horse");
    Race("horse");
    SetUpPersonaOfLevel("horse", 5);
}
