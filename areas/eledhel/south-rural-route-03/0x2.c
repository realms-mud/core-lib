//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village road corner NE");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addItem("/lib/environment/items/objects/wooden-fence.c", "west");
    addExit("east", "/areas/eledhel/south-rural-route-03/1x2.c");
    addExit("north", "/areas/eledhel/southwest-rural-three/24x0.c");
    addNonCombatCreature(({ "farmer" }));
}
