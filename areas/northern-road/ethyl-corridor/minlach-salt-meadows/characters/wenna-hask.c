//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Wenna Hask");
    short("Wenna Hask, head salt-boiler of Halidhen");
    description("Wenna's sleeves are rolled above salt-whitened wrists. "
        "She checks the iron pans herself and worries that her son "
        "Corrin has stopped writing from the 5th Division.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/wenna-haskConversation.c");
}
