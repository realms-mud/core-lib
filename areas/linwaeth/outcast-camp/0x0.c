//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The camp's small burial ground");
    addDecorator("village garden");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/areas/linwaeth/items/camp-burial-stones.c", "west");
    addExit("east", "/areas/linwaeth/outcast-camp/1x0.c");
}
