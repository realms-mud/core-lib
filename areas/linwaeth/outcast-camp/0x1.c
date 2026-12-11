//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("Mother Juno's medicine lean-to");
    addDecorator("village cottage");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/furniture/chair.c", "west");
    addObject("/areas/linwaeth/characters/mother-juno.c");
    addExit("east", "/areas/linwaeth/outcast-camp/1x1.c");
}
