//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/buildings/baseBuilding.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("copyist's shop");
    setFloorPlanType("wooden shop");
    addDescriptionTemplate("a narrow shop with a reed-pen sign");
    addSomeLightDescriptionTemplate(
        "a narrow shop with tidy windows and a reed-pen sign");
    addDimLightDescriptionTemplate("a small, bookish shop");
    addNearDarkDescriptionTemplate("the outline of a narrow shop");
}
