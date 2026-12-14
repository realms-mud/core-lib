//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/hallway.c");
    addExitWithDoor("north",
        "/areas/argalen-keep/surrounding/12x8.c",
        "/lib/environment/doors/door.c",
        "/lib/tests/support/items/domain-entry-key.c");
}
