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
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addItem("/lib/environment/items/lighting/arrow-slit.c", "west");
    addDecorator("south gate house");
    addObject("/areas/ethyl-tirath/city/characters/gate-inspector.c");
    addObject("/areas/ethyl-tirath/city/characters/gate-archer.c");
    addExit("south", "/areas/ethyl-tirath/approach/12x0.c");
    addExit("north", "/areas/ethyl-tirath/city/12x8.c");
}
