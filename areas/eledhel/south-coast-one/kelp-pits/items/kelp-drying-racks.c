//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("kelp drying racks");
    addAlias("drying racks");
    addDescriptionTemplate("low timber racks set above the shore");
    addItemTemplate("Ropes and slats hold gathered kelp clear of the "
        "tide while it dries.");
    addSomeLightDescriptionTemplate("timber kelp racks above the tide");
    addDimLightDescriptionTemplate("low racks for drying gathered kelp");
}
