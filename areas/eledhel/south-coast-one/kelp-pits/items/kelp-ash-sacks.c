//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("kelp ash sacks");
    addAlias("ash sacks");
    addDescriptionTemplate("tied sacks of kelp ash");
    addItemTemplate("The tied sacks hold the ash from the shore pits, "
        "ready for the dyers to collect.");
    addSomeLightDescriptionTemplate("tied sacks of kelp ash");
    addDimLightDescriptionTemplate("sacks stacked beside the drying racks");
}
