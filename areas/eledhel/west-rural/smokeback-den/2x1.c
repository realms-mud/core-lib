//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave north-west passage");
    setShortDescription("Coldmouth, where the ravine stream sinks");
    addFeature("/lib/environment/features/water/ravine-creek.c", "south");
    addFeature("/lib/environment/features/landforms/crag.c", "east");
    setAdditionalLongDescription("The stream slips through a slot in the "
        "limestone and vanishes underground. Cold air pours from the "
        "sinkhole even in summer; the water is too deep in the fissure to "
        "follow without a rope and breathing room.");

    addExit("west", "/areas/eledhel/west-rural/smokeback-den/1x1.c");
    addExit("north", "/areas/eledhel/west-rural/smokeback-den/2x0.c");
}
