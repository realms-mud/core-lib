//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("three burial stones");
    addAlias("memorial stones");
    addDescriptionTemplate("three plain stones set in a careful row");
    addItemTemplate("No names are cut into the stones. Brannoc has "
        "placed a small iron ring beside each one and keeps the grass "
        "trimmed by hand.");
    addSomeLightDescriptionTemplate("three stones in the short grass");
    addDimLightDescriptionTemplate("a line of low stones");
}
