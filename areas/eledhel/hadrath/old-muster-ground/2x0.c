//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("Fresh hurdle pens divide the clearing");
    addDecorator("ruined interior floor");
    addRandomCreature(({ "knifeman", "rogue" }));
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "east");
    addExit("west", "/areas/eledhel/hadrath/old-muster-ground/1x0.c");
}
