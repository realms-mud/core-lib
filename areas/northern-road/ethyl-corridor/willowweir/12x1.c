//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "west");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir/12x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir/13x1.c");
}
