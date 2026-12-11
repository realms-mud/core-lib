//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The cairn where the Aegis escort stopped");
    addDecorator("village square");
    addItem(
        "/areas/eledhel/south-coast-one/items/ambush-cairn.c", "east");
    addBuildingWithDoor(
        "/lib/environment/buildings/homes/small-wooden-house.c", "south",
        "/areas/eledhel/south-coast-one/ambush-ground/1x1.c",
        "/lib/environment/doors/plank-door.c");
    addObject(
        "/areas/eledhel/south-coast-one/characters/"
        "sergeant-brice-calder.c");
    addExit("west", "/areas/eledhel/south-coast-one/ambush-ground/0x0.c");
}
