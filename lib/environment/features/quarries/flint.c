//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("flint nodule bed");

    addAdjectives(({
        "dark flint nodules embedded in pale chalk",
        "grey-black flint with sharp glasslike fractures",
        "rounded flint lumps banded with pale cortex"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "dark flint nodules set into a chalky wall");
    addLowLightDescriptionTemplate(
        "smooth grey flint bulges among pale stone");
    addDimLightDescriptionTemplate(
        "flint nodules with sharp, glasslike fracture planes");
    addSomeLightDescriptionTemplate(
        "dark flint against chalk, showing fresh curved breaks");
    addItemTemplate("Rounded flint nodules protrude from the light matrix. "
        "Broken surfaces show smooth, curved scars and a dark glassy interior. "
        "Visitors can remove a small amount with a pick axe; an owner can "
        "assign a stonemason and foreman to work the site.");

    harvestableResource("flint", 8,
        "/lib/instances/items/materials/stone/flint.c",
        "The flint bed shows fresh, curved fracture scars.");
    harvestRequiresTool("flint", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("flint",
        "stone-quarry-flint", "flint", "stonemason", ([
            "reserve": 210,
            "output per cycle": 5,
            "capacity": 40,
            "cycle seconds": 80 * 60
        ]));
}
