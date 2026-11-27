//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Mother Tree");
    addAlias("oldest pear");
    addAlias("hoop tree");
    addDescriptionTemplate("the old pear known as the Mother Tree");
    addItemTemplate(
        "This is the oldest pear at Boughcross. At first frost, each "
        "household hangs a cask hoop here for Bough Night. Decades of "
        "rusted hoops gird the trunk, each marked for the household that "
        "tended it. The newest hoops are already rusting through.");
    addNearDarkDescriptionTemplate("an old, broad-limbed tree");
    addLowLightDescriptionTemplate("a pear tree hung with iron hoops");
    addDimLightDescriptionTemplate(
        "the old pear with rows of cask hoops around its trunk");
    addSomeLightDescriptionTemplate(
        "the Mother Tree, its trunk hung with household cask hoops");
}
