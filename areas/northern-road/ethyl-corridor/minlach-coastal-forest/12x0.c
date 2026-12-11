//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addDecorator("forest trail north-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x0.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/12x9.c");
}
