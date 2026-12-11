//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/landforms/knoll.c", "west");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/8x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/9x1.c");
}
