//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("columnar basalt quarry");

    addAdjectives(({
        "black basalt columns split along cooling joints",
        "glassy basalt ribs streaked with dark mineral sheen",
        "jagged pillars of charcoal-dark volcanic stone"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a black wall of basalt columns, broken by deep seams");
    addLowLightDescriptionTemplate(
        "dark basalt pillars with long cooling cracks");
    addDimLightDescriptionTemplate(
        "columnar basalt, its edges catching a faint glassy gleam");
    addSomeLightDescriptionTemplate(
        "black basalt columns divided by crisp cooling joints");
    addItemTemplate("The face breaks into close-packed columns left by "
        "cooling lava. Fine cracks run between the dark blocks, and black "
        "chips gather at their base. Visitors can remove a small amount with "
        "a pick axe; an owner can assign a stonemason and foreman to work "
        "the site.");

    harvestableResource("basalt", 8,
        "/lib/instances/items/materials/stone/basalt.c",
        "Freshly split basalt shows a dark, glassy edge.");
    harvestRequiresTool("basalt", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("basalt",
        "stone-quarry-basalt", "basalt", "stonemason", ([
            "reserve": 330,
            "output per cycle": 13,
            "capacity": 104,
            "cycle seconds": 75 * 60
        ]));
}
