//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/plants/common-root-beds.c",
        "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/5x1.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/7x1.c");
}
