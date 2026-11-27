//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("old claw marks");
    addAlias("claw marks");
    addAdjectives(({ "deep", "old", "parallel" }));
    addDescriptionTemplate("##Adjective## scratches cut into the pen stone");
    addItemTemplate("Four grooves cross the lowest blocks. Dust fills "
        "their edges, and their depth suggests something much larger "
        "than a rat once strained against the old chain.");
    addSomeLightDescriptionTemplate("deep, old gouges in the pen's "
        "stone blocks");
    addDimLightDescriptionTemplate("several long scratches in the masonry");
    addLowLightDescriptionTemplate("marks cut into the old stone");
    addNearDarkDescriptionTemplate("rough patches on the wall");
}
