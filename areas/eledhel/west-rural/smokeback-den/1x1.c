//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave north-east passage");
    setShortDescription("A low crawl squeezes between the bedding hollow "
        "and the spring chamber");
    addFeature("/lib/environment/features/caves/root-lattice.c", "north");
    setAdditionalLongDescription("The ceiling drops until a person must "
        "crawl. Cold air flows in from the limestone chamber beyond, "
        "carrying the sound of water draining away.");

    addExit("north", "/areas/eledhel/west-rural/smokeback-den/1x0.c");
    addExit("east", "/areas/eledhel/west-rural/smokeback-den/2x1.c");
}
