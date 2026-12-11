//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("wool tally slate");
    addAlias("tally slate");
    addAlias("cargo slate");
    addAlias("slate");
    addDescriptionTemplate("a covered wool tally slate");
    addItemTemplate("Chalk columns list flock marks and fleece loads. "
        "One mark appears twice beside the shared trough; an erased "
        "correction shows that the same ewe was counted in both folds. "
        "The last line asks that the count be checked with Mireth before "
        "anyone is charged for missing wool.");
    addSomeLightDescriptionTemplate(
        "a covered slate of wool tallies, with one corrected flock mark");
    addDimLightDescriptionTemplate("a slate hanging beneath a wooden cover");
    addLowLightDescriptionTemplate("a small covered board");
    addNearDarkDescriptionTemplate("a dark shape beneath the hedge");
}
