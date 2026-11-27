//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave south-east passage");
    setShortDescription("A dry upper gallery above the underground lake");
    addFeature("/lib/environment/features/caves/calcite-rib.c", "north");
    addExit("down", "/areas/evenholt/limestone-caves/2x1.c");
    addExit("east", "/areas/evenholt/limestone-caves/3x0.c");
}
