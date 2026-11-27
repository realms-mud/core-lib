//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Abel Crouch");
    short("Abel Crouch, cabbage grower");
    description("Abel tends the ditch bank and insists the watercourse "
        "belongs to his family.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/southern-rural/characters/abel-crouchConversation.c");
}
