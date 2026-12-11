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
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addObject(
        "/areas/northern-road/ethyl-corridor/willowweir/characters/"
        "orchard-keeper.c");
    addDecorator("village east-west road");
    addExit("down",
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/12x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/bee-border.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/lower-boughs.c");
}
