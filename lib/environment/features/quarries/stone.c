//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("weathered stone outcrop");

    addAdjectives(({
        "mixed grey stone split by old weathering",
        "rough rock face with irregular mineral grains",
        "weathered stone layers broken by natural joints"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a rough grey outcrop broken by uneven joints");
    addLowLightDescriptionTemplate(
        "mixed stone layers with worn, rounded edges");
    addDimLightDescriptionTemplate(
        "a patchwork of grey rock and scattered mineral grains");
    addSomeLightDescriptionTemplate(
        "weathered stone with coarse bands and natural joints");
    addItemTemplate("No single band dominates the outcrop: coarse grey "
        "grains, paler seams, and older fractures meet at uneven angles. The "
        "weathered face has rounded edges above a scatter of rubble. Visitors "
        "can remove a small amount with a pick axe; an owner can assign a "
        "stonemason and foreman to work the site.");

    harvestableResource("stone", 8,
        "/lib/instances/items/materials/stone/stone.c",
        "Fresh chips expose the outcrop's mixed grey layers.");
    harvestRequiresTool("stone", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("stone",
        "stone-quarry-stone", "stone", "stonemason", ([
            "reserve": 300,
            "output per cycle": 6,
            "capacity": 48,
            "cycle seconds": 60 * 60
        ]));
}
