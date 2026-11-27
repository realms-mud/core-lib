//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/buildings/baseBuilding.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("paper shop");
    setFloorPlanType("wooden shop");
    addDescriptionTemplate("a stationery shop with pale sheets in its window");
    addSomeLightDescriptionTemplate(
        "a small shop displaying neat stacks of writing paper");
    addDimLightDescriptionTemplate("a small shop with a pale window");
    addNearDarkDescriptionTemplate("a low shopfront");
}
