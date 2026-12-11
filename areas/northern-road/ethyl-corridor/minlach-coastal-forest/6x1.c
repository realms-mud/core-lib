//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/clearing.c");
    addDecorator("farm path south dead end");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/6x2.c");
}
