//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/buildings/baseBuilding.c";

protected void Setup()
{
    Name("Town School");
    InteriorType("brick building");
    setFloorPlanType("school");
    addAdjectives(({ "modest", "red-brick", "sunlit", "weathered" }));
    addDescriptionTemplate("a ##Adjective## school on Orchard Lane");
    addItemTemplate("The school has one broad classroom window and a "
        "narrower room at the back. A hand-painted sign shows a slate "
        "and a sprig of orchard leaves.");
    addSomeLightDescriptionTemplate(
        "a modest brick school with a slate-and-leaf sign");
    addDimLightDescriptionTemplate("a low brick school with lit windows");
}
