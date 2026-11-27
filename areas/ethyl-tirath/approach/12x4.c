//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "center");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addDecorator("village road T-east");
    addExit("north", "/areas/ethyl-tirath/approach/12x3.c");
    addExit("south", "/areas/ethyl-tirath/approach/12x5.c");
    addExit("east", "/areas/ethyl-tirath/approach/13x4.c");
}
