//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The lane beneath Eledhel's south wall");
    addDecorator("farm path north-east bend");

    addExit("east", "/areas/eledhel/southern-rural/1x0.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addExit("north", "/areas/eledhel/southern-rural/0x1.c");
    addFeature("/lib/environment/features/paths/road.c", "north");
}

