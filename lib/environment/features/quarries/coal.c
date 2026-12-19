//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("coal seam outcrop");

    addAdjectives(({
        "dull black coal layered between grey rock",
        "sooty coal seam with a faint resinous sheen",
        "splintered bands of compact carbon-rich coal"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a deep black coal seam, nearly lost against the rock");
    addLowLightDescriptionTemplate(
        "a dark coal band leaving soot along its edges");
    addDimLightDescriptionTemplate(
        "layered coal with a faint, uneven mineral shine");
    addSomeLightDescriptionTemplate(
        "black coal bands set between pale fractured layers");
    addItemTemplate("The seam runs in narrow black bands through grey host "
        "rock. Its uneven surface leaves a trace of soot, while thin mineral "
        "layers split around the darker coal. Visitors can remove a small "
        "amount with a pick axe; an owner can assign a stonemason and foreman "
        "to work the site.");

    harvestableResource("coal", 8,
        "/lib/instances/items/materials/stone/coal.c",
        "The freshly exposed coal is black and lightly sooted.");
    harvestRequiresTool("coal", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("coal",
        "stone-quarry-coal", "coal", "stonemason", ([
            "reserve": 240,
            "output per cycle": 8,
            "capacity": 64,
            "cycle seconds": 65 * 60
        ]));
}
