//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Thessa");
    short("Thessa, head of the rope-walk");
    description("Thessa tests a length of hemp rope against the workbench, "
        "looking for the small flaws that become large ones under strain.");
    Gender("female");
    Race("human");
    addConversation("/areas/arthellyn/characters/thessaConversation.c");
}
