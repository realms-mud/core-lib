//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("restricted works notice");
    addAlias("works notice");
    addAlias("restricted notice");
    addDescriptionTemplate("a notice marking the concession's "
        "restricted works");
    addItemTemplate("The notice states that the upper caverns and ledges are "
        "restricted to the concession's workers. Visitors must stay on the "
        "hiring-yard path and ask Neldras before entering any work area.");
    addNearDarkDescriptionTemplate("a notice board fixed beside the path");
    addLowLightDescriptionTemplate("a posted notice beside the path");
    addDimLightDescriptionTemplate("a notice warning visitors away from "
        "restricted works");
    addSomeLightDescriptionTemplate("a clear notice about restricted works");
}
