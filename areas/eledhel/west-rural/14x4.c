//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/generatedEnvironment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The ravine path ends at a warning board and a "
        "blackened limestone mouth");
    addFeature("/lib/environment/features/water/canyon-dry-bed.c", "northeast");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    addItem("/lib/environment/items/objects/notice-board.c", "west");
    setAdditionalLongDescription("A warning board says a black bear has "
        "made its den below, and that the danger here is far beyond the "
        "surrounding woods. Singed fur is caught in the bramble; a broad "
        "paw print disappears beneath the limestone lip.");

    addExit("east", "/areas/eledhel/west-rural/15x4.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addExit("west", "/areas/eledhel/west-rural/13x4.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addExit("down", "/areas/eledhel/west-rural/smokeback-den/0x0.c");
}
