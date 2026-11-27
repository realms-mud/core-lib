//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/buildings/baseBuilding.c";

protected void Setup()
{
    Name("Kell's Cart Yard");
    InteriorType("wood building");
    setFloorPlanType("stable");
    addAdjectives(({ "busy", "timber", "broad", "well-kept" }));
    addDescriptionTemplate("a ##Adjective## cart yard with a wide gate");
    addItemTemplate("The yard's gate is broad enough for a loaded wagon. "
        "Clean cobbles, painted signs, and a tidy office give the place "
        "the air of a reliable business.");
    addSomeLightDescriptionTemplate(
        "a well-kept cart yard behind a wide timber gate");
    addDimLightDescriptionTemplate("a broad gate and a row of sheds");
}
