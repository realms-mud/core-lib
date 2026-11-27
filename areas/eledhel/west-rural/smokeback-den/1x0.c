//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave south-west passage");
    setShortDescription("The honey-sticky bedding hollow");
    addFeature("/lib/environment/features/caves/root-lattice.c", "north");
    setAdditionalLongDescription("Crushed wax and comb are ground into "
        "the bedding. Deep claw gouges score the limestone beside the "
        "narrow crawl, and heavy tracks cross the sticky floor.");

    addExit("west", "/areas/eledhel/west-rural/smokeback-den/0x0.c");
    addExit("south", "/areas/eledhel/west-rural/smokeback-den/1x1.c");
    addExit("down", "/areas/eledhel/west-rural/smokeback-den/2x0.c");
}
