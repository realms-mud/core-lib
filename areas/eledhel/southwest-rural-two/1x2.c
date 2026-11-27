//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/generatedEnvironment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("farm path south-east bend");

    addExit("east", "/areas/eledhel/southwest-rural-two/1x3.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addExit("south", "/areas/eledhel/southwest-rural-two/0x2.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("south", "/areas/eledhel/southwest-rural-two/0x2.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
}

