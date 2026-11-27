//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "center");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addDecorator("north-south road");
    addExit("south", "/areas/ethyl-tirath/city/12x2.c");
    addExit("north", "/areas/ethyl-tirath/city/12x0.c");
}
