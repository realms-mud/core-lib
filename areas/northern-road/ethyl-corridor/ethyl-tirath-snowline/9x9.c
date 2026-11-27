//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/landforms/hillock.c", "south");
    addItem("/lib/environment/items/objects/flagpole.c", "north");
    addDecorator("forest trail east");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/10x9.c");
}
