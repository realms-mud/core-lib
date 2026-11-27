//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("village road corner NE");
    addFeature("/lib/environment/features/water/brook.c");
    addExit("east", "/areas/arthellyn/grounds/18x2.c");
    addExit("north", "/areas/arthellyn/grounds/17x1.c");
}
