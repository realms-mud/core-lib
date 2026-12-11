//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/vegetation/marked-timber.c",
        "south");
    addItem("/lib/environment/items/objects/woodpile.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/15x2.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x2.c");
}
