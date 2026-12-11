//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The road verge at the old ambush ground");
    addDecorator("village square");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem(
        "/areas/eledhel/south-coast-one/items/burned-wagon-iron.c", "north");
    addExit("west", "/areas/eledhel/south-coast-one/12x4.c");
    addExit("east", "/areas/eledhel/south-coast-one/ambush-ground/1x0.c");
}
