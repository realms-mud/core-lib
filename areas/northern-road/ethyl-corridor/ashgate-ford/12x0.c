//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "northwest");
    addItem("/lib/environment/items/objects/milestone.c", "northeast");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/ashgate-ford/13x0.c");
    addExit("north", "/areas/ethyl-tirath/approach/12x9.c");
}
