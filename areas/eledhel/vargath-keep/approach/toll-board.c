//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("concession toll board");
    addAlias("toll board");
    addAlias("concession notice");
    addDescriptionTemplate("a toll board fixed beside the cart road");
    addNearDarkDescriptionTemplate("a dark board beside the track");
    addLowLightDescriptionTemplate("a posted board beside the track");
    addDimLightDescriptionTemplate("a toll board bearing an official seal");
    addSomeLightDescriptionTemplate(
        "a toll board bearing the crown's concession seal");
    addItemTemplate("The notice bears the crown's concession seal and "
        "Vargath's signature. Loaded carts carrying iron from the works "
        "owe the stated toll. Foot travelers pay nothing, but must "
        "announce themselves at the post; the road does not grant "
        "permission to enter the works.");
}
