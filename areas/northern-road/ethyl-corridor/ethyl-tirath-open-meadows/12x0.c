//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/landforms/vale.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x0.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/12x9.c");
}
