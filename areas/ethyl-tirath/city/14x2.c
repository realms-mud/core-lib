//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/floors/cobblestone-floor.c",
        "center");
    addBuildingWithDoor("/lib/environment/buildings/homes/wooden-house.c",
        "east", "/areas/ethyl-tirath/city/home/0x0.c",
        "/lib/environment/doors/plank-door.c");
    addDecorator("1x1 building type 5");
    addExit("west", "/areas/ethyl-tirath/city/13x2.c");
}
