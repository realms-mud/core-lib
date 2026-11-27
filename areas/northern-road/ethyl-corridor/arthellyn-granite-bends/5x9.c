//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/water/shallow-ford.c", "south");
    addFeature("/lib/environment/features/trees/willow-stand.c", "west");
    addDecorator("village tree");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/6x9.c");
}
