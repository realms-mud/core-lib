//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/outlaw-warning-sign.c", "north");
    addDecorator("village road corner SW");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x2.c");
}
