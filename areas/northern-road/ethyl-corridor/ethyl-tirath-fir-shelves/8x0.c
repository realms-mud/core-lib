//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/landforms/hillock.c", "north");
    addFeature("/lib/environment/features/trees/fir-stand.c", "east");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addItem("/lib/environment/items/objects/hay-bale.c", "south");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/9x0.c");
}
