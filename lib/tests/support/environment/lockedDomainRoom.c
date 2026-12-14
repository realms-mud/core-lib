//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    addExitWithDoor("east",
        "/areas/argalen-keep/keep-interior/5x6.c",
        "/lib/environment/doors/door.c",
        "/lib/tests/support/items/domain-entry-key.c");
}
