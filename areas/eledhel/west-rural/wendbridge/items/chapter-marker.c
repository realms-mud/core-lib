//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("linen chapter marker");
    addAlias("chapter marker");
    addAlias("linen marker");
    addAdjectives(({ "narrow", "folded", "plain", "linen" }));
    addDescriptionTemplate("a ##Adjective## marker tucked between book pages");
    addItemTemplate("The strip rests at the chapter \"On River Fords and "
        "Defense\" in a well-used military chronicle.");
}
