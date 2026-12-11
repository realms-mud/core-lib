//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A low trench beneath the old camp's south wall");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "west");
    addRandomCreature(({ "rat", "knifeman" }));
    addExit("north", "/areas/eledhel/hadrath/old-muster-ground/1x1.c");
    addExit("east", "/areas/eledhel/hadrath/old-muster-ground/2x2.c");
}
