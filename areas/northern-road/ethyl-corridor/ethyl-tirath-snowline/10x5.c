//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/water/spring.c", "south");
    addFeature("/lib/environment/features/landforms/hollow.c", "north");
    addItem("/lib/environment/items/objects/water-trough.c", "west");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/11x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/9x5.c");
}
