//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("false-floor seam");
    addAlias("loose floorboard");
    addDescriptionTemplate("a clean seam in the shed's false floor");
    addItemTemplate("The boards fit too neatly around one square of the "
        "floor. No cargo is visible. The shed's lock remains unopened.");
    addSomeLightDescriptionTemplate(
        "a clean seam crosses one square of the shed floor");
    addDimLightDescriptionTemplate(
        "one floorboard looks newer than the rest");
}
