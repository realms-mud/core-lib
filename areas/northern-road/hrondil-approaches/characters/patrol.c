//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Cerdan");
    short("Cerdan, a northern road patrolman");
    description("Cerdan rides between the Tor Gap and Hrondil Cross, "
        "watching for sheep-lifters and lost travelers. He hopes to "
        "marry Nia Garrow and worries that a patrol horse is all he "
        "has to offer her family.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("swordsman", 4);
}
