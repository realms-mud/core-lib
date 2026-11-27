//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave south-east passage");
    setShortDescription("The den mouth, thick with the smell of wet fur "
        "and honey");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addFeature("/lib/environment/features/caves/root-lattice.c", "east");
    setAdditionalLongDescription("The bear musk is fresh, close, and "
        "strong enough to sting the nose. A long singed stripe marks the "
        "fur caught along the stone at shoulder height.");

    addObject("/areas/eledhel/west-rural/smokeback-den/smokeback.c");

    addExit("up", "/areas/eledhel/west-rural/14x4.c");
    addExit("east", "/areas/eledhel/west-rural/smokeback-den/1x0.c");
}
