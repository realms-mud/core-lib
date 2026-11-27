//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("toll ledger");
    addAlias("toll book");
    addAlias("bridge ledger");
    addAdjectives(({ "open", "ink-stained", "leather-bound", "well-kept" }));
    addDescriptionTemplate("an ##Adjective## toll ledger");
    addItemTemplate("The narrow columns record each crossing and its fee. "
        "Recent totals are a third lower than the traffic warrants.");
}
