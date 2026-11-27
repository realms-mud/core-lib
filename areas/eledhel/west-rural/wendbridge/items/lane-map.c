//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("lane map");
    addAlias("map of lanes");
    addAlias("warden's map");
    addAdjectives(({ "pinned", "annotated", "hand-drawn", "creased" }));
    addDescriptionTemplate("a ##Adjective## map of the west-rural lanes");
    addItemTemplate("The map marks the road, the Galdur and Karendur turns, "
        "and the Aelgil and Denlap lanes. A faint back lane is pencilled "
        "behind the hedges.");
}
