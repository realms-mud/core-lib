//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Tharil");
    short("Tharil, a pilgrim resting by the old shrine");
    description("Tharil is walking south from the farms near Eledhel, "
        "stopping at old roadside shrines to leave a stone for her family. "
        "She asks after the state of the road and carries no tales of "
        "anything beyond ordinary travelers and weather.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 1);
}
