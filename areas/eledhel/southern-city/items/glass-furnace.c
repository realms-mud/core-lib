//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("glass furnace");
    addAlias("furnace");
    addAlias("glassblower's furnace");
    addAdjectives(({ "stone", "brick-lined", "glowing", "hot" }));
    addDescriptionTemplate("a ##Adjective## glass furnace");
    addItemTemplate("A brick-lined furnace holds the steady heat needed "
        "to soften glass. A narrow opening lets the blower gather a "
        "small amount onto the end of a hollow iron pipe.");
    addSomeLightDescriptionTemplate("a glass furnace glowing behind "
        "its iron mouth");
    addDimLightDescriptionTemplate("a furnace mouth shines with heat");
}
