//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner NE");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/trees/alder-stand.c", "north");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/10x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x4.c");
}
