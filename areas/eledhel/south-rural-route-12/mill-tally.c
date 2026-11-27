//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("mill tally");
    addAlias("grain tag");
    addAlias("wooden tally");
    addAdjectives(({ "water-swollen", "notched", "blue-marked" }));
    addDescriptionTemplate("a ##Adjective## mill tally");
    addItemTemplate("The wooden tag is caught beneath the bridge rail "
        "where the mill race passes under the King's Road. Three short "
        "cuts at one end match the Aelwen miller's mark. The strap "
        "groove is split through, and damp rye chaff clings to the "
        "broken edge. It looks like a delivery lost to water, not a "
        "sign of anything stranger.");
    addSomeLightDescriptionTemplate(
        "a notched mill tally caught under the bridge rail");
    addDimLightDescriptionTemplate(
        "a small wooden tag beneath the bridge rail");
    addLowLightDescriptionTemplate(
        "a dark sliver caught beside the mill race");
    addNearDarkDescriptionTemplate(
        "a small shape caught below the road bridge");
}
