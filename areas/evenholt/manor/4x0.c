//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addDecorator("keep interior west wall entry");
    setShortDescription(
        "The old Aegis armoury, with Aglaradan's cloak and quiver beside "
        "the crossbow nobody uses");
    addItem("/lib/environment/items/military/weapon-rack.c", "north");
    addItem("/lib/environment/items/military/armor-stand.c", "east");
    addItem("/lib/environment/items/furniture/chest.c", "south");
    addExit("west", "/areas/evenholt/manor/3x0.c");
}
