//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/pond.c", "north");
    addFeature("/lib/environment/features/trees/willow-stand.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x0.c");
}
