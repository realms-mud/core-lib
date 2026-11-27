//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/tundra.c");
    addFeature("/lib/environment/features/landforms/hollow.c", "north");
    addItem("/lib/environment/items/lighting/lantern.c", "west");
    addDecorator("forest trail east");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/10x3.c");
}
