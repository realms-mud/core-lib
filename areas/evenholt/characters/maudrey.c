//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Maudrey");
    short("Maudrey, Evenholt's cook and housekeeper");
    description("Maudrey keeps the old iron pot simmering and the "
        "household fed. She can tell when Aglaradan is brooding by "
        "how long he lets his coffee go cold.");

    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 5);
    addConversation("/areas/evenholt/characters/conversations/maudrey.c");
}
