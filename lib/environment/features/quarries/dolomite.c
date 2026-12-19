//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("crystalline dolomite quarry");

    addAdjectives(({
        "buff dolomite with a sugary crystal texture",
        "rose-tinted dolomite broken by pale veins",
        "cream stone sparkling with fine dolomite crystals"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a warm-toned dolomite face with faint crystal sparkle");
    addLowLightDescriptionTemplate(
        "buff dolomite crossed by narrow pale mineral veins");
    addDimLightDescriptionTemplate(
        "fine dolomite crystals glinting across a broken face");
    addSomeLightDescriptionTemplate(
        "cream and rose dolomite with a granular crystal luster");
    addItemTemplate("The buff stone has a granular, almost sugary texture, "
        "with pale veins threading through it. Small crystal faces catch the "
        "light where the dolomite has fractured. Visitors can remove a small "
        "amount with a pick axe; an owner can assign a stonemason and foreman "
        "to work the site.");

    harvestableResource("dolomite", 8,
        "/lib/instances/items/materials/stone/dolomite.c",
        "New fractures expose fine, pale dolomite crystals.");
    harvestRequiresTool("dolomite", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("dolomite",
        "stone-quarry-dolomite", "dolomite", "stonemason", ([
            "reserve": 270,
            "output per cycle": 7,
            "capacity": 56,
            "cycle seconds": 70 * 60
        ]));
}
