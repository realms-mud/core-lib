//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("ruined roadside shrine");
    addAlias("roadside shrine");
    addAlias("stone shrine");
    addDescriptionTemplate("a low shrine of weathered local stone");
    addNearDarkDescriptionTemplate("a broken stone niche beside the road");
    addLowLightDescriptionTemplate("a low shrine set back from the King's Road");
    addDimLightDescriptionTemplate("a worn shrine with a shallow offering ledge");
    addSomeLightDescriptionTemplate(
        "a cared-for but crumbling roadside shrine");
    addItemTemplate("The roof has fallen, leaving a shallow stone ledge "
        "sheltered by the remaining side wall. A cup of clean water, "
        "small coins, and smooth field stones have been left there. "
        "Someone has swept the ground and pulled weeds from the threshold. "
        "There is no image or inscription to name whom the shrine served.");
}
