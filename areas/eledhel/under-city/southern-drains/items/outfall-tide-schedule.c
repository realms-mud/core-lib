//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("outfall tide schedule");
    addAlias("tide schedule");
    addAlias("drainwarden tide board");
    addAdjectives(({ "chalked", "drainwarden" }));
    addDescriptionTemplate("a ##Adjective## tide schedule");
    addItemTemplate("The board gives a repeating real-time one-hour cycle: "
        "fifteen minutes each at low water, rising water, high water, and "
        "falling water. The last three rooms flood only during high water. "
        "The route west stays open, and the Outfall Gate remains barred at "
        "every tide.");
    addSomeLightDescriptionTemplate(
        "a chalked tide schedule beside the eastern channel");
    addDimLightDescriptionTemplate("a pale tide board");
}
