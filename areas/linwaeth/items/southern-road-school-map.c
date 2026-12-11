//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("southern road chalk map");
    addAlias("road map");
    addDescriptionTemplate("a chalk map of the road south from Linwaeth");
    addItemTemplate("The line runs from Eledhel through Linwaeth to "
        "Anor. Tobias has marked the villages and road stages but leaves "
        "distances for his pupils to calculate from the atlas.");
    addSomeLightDescriptionTemplate("a chalk map ending at Anor");
    addDimLightDescriptionTemplate("a map with a road drawn south");
}
