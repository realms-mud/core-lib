//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("wool tally tag");
    addAlias("fleece tally");
    addAlias("split tally tag");
    addDescriptionTemplate("a split wooden wool tally tag");
    addItemTemplate("One half of a small tally tag lies against the drain. "
        "A length of blue wool is caught through its hole, and rain has "
        "blurred the destination mark. The paired cuts show that a fleece "
        "bundle was weighed, but not where it was sent.");
}
