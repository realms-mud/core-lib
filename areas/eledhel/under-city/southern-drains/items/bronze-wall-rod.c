//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("bronze wall rod");
    addAlias("bronze rod");
    addAdjectives(({ "smooth", "bronze", "fixed" }));
    addDescriptionTemplate("a ##Adjective## rod set in the wall");
    addItemTemplate("The rod slides a finger's breadth beneath the stone, "
        "then stops. There is no seam or opening around it.");
    addSomeLightDescriptionTemplate(
        "a bronze rod set into a blank stone wall");
    addDimLightDescriptionTemplate("a smooth bronze rod in the stone");
}
