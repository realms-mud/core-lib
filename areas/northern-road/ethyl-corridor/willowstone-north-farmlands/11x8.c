//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/plants/oat-field.c", "east");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x7.c");
}
