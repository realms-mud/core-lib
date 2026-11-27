//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setStateMachine("/areas/argalen-keep/state-machine/argalen-keep-quest.c");

    setInterior("/lib/environment/interiors/hallway.c");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addDecorator("keep interior west alcove north-south entry");
    addObject("/areas/argalen-keep/characters/alana/alana.c");

    addExitWithDoor("south",
        "/areas/argalen-keep/keep-interior/3x4.c");
    addExit("east",
        "/areas/argalen-keep/keep-interior/4x5.c");
    addExitWithDoor("north",
        "/areas/argalen-keep/keep-interior/3x6.c");
}
