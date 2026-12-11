//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("The working yard of Kell's cart business");
    addDecorator("village square");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");
    addItem("/lib/environment/items/objects/wagon.c", "north");
    addObject("/areas/linwaeth/characters/ambrose-kell.c");
    addExitWithDoor("west", "/areas/linwaeth/13x5.c",
        "/lib/environment/doors/plank-door.c");
    addExit("east", "/areas/linwaeth/kell-cart-yard/1x0.c");
    addExit("south", "/areas/linwaeth/kell-cart-yard/0x1.c");
}
