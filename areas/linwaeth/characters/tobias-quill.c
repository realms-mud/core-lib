//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Tobias Quill");
    short("Tobias Quill, schoolmaster of Linwaeth");
    description("Tobias teaches letters, sums, and the difference "
        "between a town's record and a poet's claim.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation("/areas/linwaeth/characters/tobias-quillConversation.c");
}
