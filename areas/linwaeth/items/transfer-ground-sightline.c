//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("sightline to Kell's transfer ground");
    addAlias("transfer ground view");
    addDescriptionTemplate("a gap between roofs overlooking the "
        "transfer ground");
    addItemTemplate("Carts move through the ground at 14x8, but the "
        "distance and roofline hide faces, cargo, and markings. This view "
        "shows where to watch, not what the loads contain.");
    addSomeLightDescriptionTemplate(
        "a roof gap overlooking the distant transfer ground");
    addDimLightDescriptionTemplate("a narrow view between the roofs");
}
