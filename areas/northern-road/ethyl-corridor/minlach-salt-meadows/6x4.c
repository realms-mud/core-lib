//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/spring.c");
    addFeature("/lib/environment/features/landforms/hollow.c", "west");
    addDecorator("farm path south dead end");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/6x5.c");
}
