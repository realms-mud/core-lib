//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("cracked skylight");
    addAlias("skylight");
    addAlias("salt spray");
    addAlias("salt crust");
    addDescriptionTemplate("a cracked skylight with a pale salt crust "
        "along its lower frame");
    addItemTemplate("A fine crack crosses the pane. Salt crystals and "
        "dried spray cling to the inner frame above the figurehead's "
        "streaked paint.");
}
