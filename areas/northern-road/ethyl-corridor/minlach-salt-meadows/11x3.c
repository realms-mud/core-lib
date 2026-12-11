//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The drove skirts a low saltgrass ridge");
    addFeature("/lib/environment/features/paths/path.c");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x3.c");
}
