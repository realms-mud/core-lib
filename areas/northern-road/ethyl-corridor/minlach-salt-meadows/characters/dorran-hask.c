//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Dorran Hask");
    short("Dorran Hask, keeper of Halidhen's night boats");
    description("Dorran keeps two shallow boats under a tarred canvas "
        "lean-to. He jokes about untaxed fish, but watches the road "
        "whenever the tide begins to fall.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("fisherman", 3);
    addConversation("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/dorran-haskConversation.c");
}
