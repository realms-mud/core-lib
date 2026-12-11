//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/well-travelled-path.c",
        "east");
    addFeature("/lib/environment/features/trees/oak-stand.c", "south");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/17x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/18x5.c");
}
