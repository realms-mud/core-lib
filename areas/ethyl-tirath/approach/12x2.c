//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "center");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "east");
    addDecorator("village north-south road");
    addExit("north", "/areas/ethyl-tirath/approach/12x1.c");
    addExit("south", "/areas/ethyl-tirath/approach/12x3.c");
}
