//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addItem("/lib/environment/items/objects/hay-bale.c", "east");
    addNonCombatCreature(({ "white-tail deer" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/9x4.c");
}
