//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave south-east passage");
    setShortDescription("A twenty-foot swim crosses four feet of swift "
        "water below inches of air");
    addFeature("/lib/environment/features/caves/calcite-rib.c", "north");
    addExit("south", "/areas/eledhel/vargath-keep/limestone-caves/3x2.c");
    addExit("east", "/areas/eledhel/vargath-keep/limestone-caves/4x1.c");
}
