//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "south");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir/15x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir/13x5.c");
}
