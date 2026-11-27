//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A narrow road skirts the first kitchen plots");
    addDecorator("farm path south-east bend");

    addExit("south", "/areas/eledhel/southern-rural/0x1.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addExit("east", "/areas/eledhel/southern-rural/1x2.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

