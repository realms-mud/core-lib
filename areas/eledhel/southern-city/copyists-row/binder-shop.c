//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/buildings/baseBuilding.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("bookbinder's shop");
    setFloorPlanType("wooden shop");
    addDescriptionTemplate("a bookbinder's shop with a broad front window");
    addSomeLightDescriptionTemplate(
        "a bookbinder's shop with leather scraps in the window");
    addDimLightDescriptionTemplate("a small workshop with a broad window");
    addNearDarkDescriptionTemplate("the outline of a small workshop");
}
