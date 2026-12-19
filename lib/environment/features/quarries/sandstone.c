//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("layered sandstone quarry");

    addAdjectives(({
        "amber sandstone banded by iron-rich layers",
        "fine-grained red sandstone with wind-cut ripples",
        "golden stone layered in gently wavering beds"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "warm sandstone bands fading into a shadowed wall");
    addLowLightDescriptionTemplate(
        "amber beds traced by darker iron-rich stripes");
    addDimLightDescriptionTemplate(
        "fine grains and shallow ripples across red sandstone");
    addSomeLightDescriptionTemplate(
        "golden sandstone with clear, wavering layers");
    addItemTemplate("Fine grains form shallow ripples across the face, and "
        "iron staining leaves red-brown bands between the golden layers. The "
        "beds dip gently toward the quarry floor. Visitors can remove a small "
        "amount with a pick axe; an owner can assign a stonemason and foreman "
        "to work the site.");

    harvestableResource("sandstone", 8,
        "/lib/instances/items/materials/stone/sandstone.c",
        "Fresh sandstone shows fine grains and iron-colored bands.");
    harvestRequiresTool("sandstone", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("sandstone",
        "stone-quarry-sandstone", "sandstone", "stonemason", ([
            "reserve": 480,
            "output per cycle": 12,
            "capacity": 96,
            "cycle seconds": 50 * 60
        ]));
}
