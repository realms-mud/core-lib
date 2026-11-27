//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/floors/flagstone-floor.c",
        "center");
    addBuildingWithDoor("/lib/environment/buildings/civic/city-hall.c",
        "east", "/areas/ethyl-tirath/city/magistrate/0x0.c",
        "/lib/environment/doors/plank-door.c");
    addDecorator("building vertical left");
    addExit("west", "/areas/ethyl-tirath/city/13x4.c");
}
