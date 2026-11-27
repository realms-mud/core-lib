//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A cart spur ends at a muddy headland");
    addDecorator("farm path west dead end");

    addExit("west", "/areas/eledhel/southern-rural/3x9.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
}

