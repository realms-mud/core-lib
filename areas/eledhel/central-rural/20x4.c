//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The common granary");
    addDecorator("keep interior east entry alcove");
    addItem("/lib/environment/items/objects/sack-pile.c", "north");
    addItem("/lib/environment/items/records/ledger-desk.c", "south");
    addItem("/lib/environment/items/lighting/window.c", "east");
    addItem("/lib/environment/items/lighting/oil-lamp.c", "west");
    addObject("/areas/eledhel/central-rural/characters/nessa/nessa.c");
    addShop("/lib/environment/shopInventories/provisions.c");
    addInvestigationClue("granary and mill ledgers",
        "/areas/eledhel/central-rural/quests/a-thumb-short.c",
        "compareLedgers",
        "Nessa's ledger and Torven's loading book agree on the number "
        "of sacks, but the recorded weights differ by a thumb per sack.");
    addExitWithDoor("east", "/areas/eledhel/central-rural/21x4.c",
        "/lib/environment/doors/plank-door.c");
}
