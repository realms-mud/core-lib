//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/landforms/dell.c", "north");
    addFeature("/lib/environment/features/trees/ash-stand.c", "west");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/9x4.c");
}
