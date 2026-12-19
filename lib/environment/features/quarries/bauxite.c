//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("iron-red bauxite quarry");

    addAdjectives(({
        "rust-red bauxite stained with iron",
        "porous ochre rock riddled with soft pockets",
        "red-brown bauxite bands beneath pale soil"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a muted red seam of porous bauxite");
    addLowLightDescriptionTemplate(
        "iron-red bauxite mottled with darker earthy patches");
    addDimLightDescriptionTemplate(
        "bauxite's rusty bands and small porous hollows");
    addSomeLightDescriptionTemplate(
        "rust-red bauxite with ochre streaks and pitted faces");
    addItemTemplate("The exposed bauxite is earthy and pitted, with red "
        "iron stains crossing its ochre surface. Loose grains collect where "
        "the softer pockets have weathered away. Visitors can remove a small "
        "amount with a pick axe; an owner can assign a stonemason and foreman "
        "to work the site.");

    harvestableResource("bauxite", 8,
        "/lib/instances/items/materials/stone/bauxite.c",
        "The bauxite face is pitted where fresh pieces were split.");
    harvestRequiresTool("bauxite", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("bauxite",
        "stone-quarry-bauxite", "bauxite", "stonemason", ([
            "reserve": 90,
            "output per cycle": 1,
            "capacity": 12,
            "cycle seconds": 150 * 60
        ]));
}
