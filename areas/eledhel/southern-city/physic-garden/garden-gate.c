//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/buildings/baseBuilding.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("physic garden gate");
    setFloorPlanType("trade");
    addDescriptionTemplate("a low stone gate into a walled herb garden");
    addSomeLightDescriptionTemplate(
        "a low stone gate set between old garden walls");
    addDimLightDescriptionTemplate("a gate in the garden wall");
    addNearDarkDescriptionTemplate("a dark gap in a low wall");
}
