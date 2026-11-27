//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("The homes behind the Werric court");
    addDecorator("village square");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "north");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");
    addExit("north", "/areas/linwaeth/11x4.c");
    addExit("east", "/areas/linwaeth/12x5.c");
    addExit("down", "/areas/linwaeth/south-wall-culvert/2x0.c");
    addBuildingWithDoor(
        "/areas/linwaeth/buildings/town-school.c", "south",
        "/areas/linwaeth/town-school/0x0.c",
        "/lib/environment/doors/plank-door.c");
}
