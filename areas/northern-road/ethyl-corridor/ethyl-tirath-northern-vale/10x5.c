//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addItem("/lib/environment/items/objects/feeding-trough.c", "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addNonCombatCreature(({ "white-tail deer" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/11x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/9x5.c");
}
