//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The toll bar at Wendbridge");
    addFeature("/lib/environment/features/water/brook.c", "southeast");
    addFeature("/lib/environment/features/trees/ironwood-stand.c", "southeast");
    addItem("/areas/eledhel/west-rural/wendbridge/items/toll-bar.c",
        "north");

    addExit("east", "/areas/eledhel/west-rural/15x5.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addExit("west", "/areas/eledhel/west-rural/13x5.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addExit("north", "/areas/eledhel/west-rural/wendbridge/0x0.c");

    addRandomCreature(({"ruffian","outlaw","coyote","white-tail deer"}));
}
