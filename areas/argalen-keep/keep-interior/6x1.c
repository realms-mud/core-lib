//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setStateMachine("/areas/argalen-keep/state-machine/argalen-keep-quest.c");

    setInterior("/lib/environment/interiors/courtyard.c");
    addItem("/lib/environment/items/objects/flower-box.c", "north");
    addItem("/lib/environment/items/furniture/pet-bed.c", "south");
    addInvestigationClue("Bramble's bed",
        "/areas/argalen-keep/quests/raven-is-missing.c",
        "findRaven", "A black wooden raven is caught in the straw. "
        "Its beak and one wing have been chewed, but its carved eyes "
        "are still carefully painted.");
    addDecorator("keep interior east alcove");

    addExit("west",
        "/areas/argalen-keep/keep-interior/5x1.c");
}
