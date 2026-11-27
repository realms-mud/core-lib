//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("village road corner SW");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addExit("south", "/areas/arthellyn/grounds/22x2.c");
    addExit("west", "/areas/arthellyn/grounds/21x1.c");
}
