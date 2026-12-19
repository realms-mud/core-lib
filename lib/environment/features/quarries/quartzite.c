//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("hard quartzite ridge");

    addAdjectives(({
        "pale quartzite fused into a glassy hard ridge",
        "white quartz grains locked in a dense crystalline mass",
        "pink quartzite marked by rusty seams"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a pale ridge of tightly fused quartz grains");
    addLowLightDescriptionTemplate(
        "hard quartzite with a glassy, uneven surface");
    addDimLightDescriptionTemplate(
        "interlocking quartz grains catching narrow highlights");
    addSomeLightDescriptionTemplate(
        "a crystalline quartzite face sparkling in the light");
    addItemTemplate("The grains have fused into a hard, glassy mass with no "
        "loose sand between them. Rust-colored seams cut through the pale ridge "
        "in short, irregular lines. Visitors can remove a small amount with a "
        "pick axe; an owner can assign a stonemason and foreman to work the "
        "site.");

    harvestableResource("quartzite", 8,
        "/lib/instances/items/materials/stone/quartzite.c",
        "The quartzite breaks with a hard, bright crystalline edge.");
    harvestRequiresTool("quartzite", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("quartzite",
        "stone-quarry-quartzite", "quartzite", "stonemason", ([
            "reserve": 120,
            "output per cycle": 2,
            "capacity": 20,
            "cycle seconds": 2 * 60 * 60
        ]));
}
