//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave south-east passage");
    setShortDescription("The old den beneath the burned beech");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addFeature("/lib/environment/features/caves/root-lattice.c", "east");
    setAdditionalLongDescription("From the sheltered lip, the old den "
        "opens to daylight. Its burnt beech roots hang over the mouth, "
        "blackened where Gant's charcoal smoke drove the bear from her "
        "winter hollow. The stone here is older, dry, and free of honey.");

    addExit("south", "/areas/eledhel/west-rural/smokeback-den/2x1.c");
    addExit("up", "/areas/eledhel/west-rural/smokeback-den/1x0.c");
}
