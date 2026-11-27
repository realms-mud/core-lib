//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/landforms/promontory.c", "east");
    addItem("/lib/environment/items/objects/milestone.c", "north");
    addDecorator("village tree");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x2.c");
}
