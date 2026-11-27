//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Saelwen");
    short("Saelwen, a guide of the cliff road");
    description("Saelwen wears a plain blue cloth around her left arm, "
        "marked with the house insignia. She watches the flagstaffs "
        "before she turns her attention to travelers.");
    Gender("female");
    Race("elf");
    SetUpPersonaOfLevel("city guard", 5);
    addConversation(
        "/areas/arthellyn/characters/blue-cloth-guideConversation.c");
}
