//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("bedded limestone quarry");

    addAdjectives(({
        "pale limestone stacked in broad bedding planes",
        "shell-marked limestone with thin calcite seams",
        "weathered cream stone carrying old sea-bed traces"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "pale limestone ledges with a few shallow shell marks");
    addLowLightDescriptionTemplate(
        "cream-colored beds divided by narrow seams");
    addDimLightDescriptionTemplate(
        "layered limestone with faint fossil shapes");
    addSomeLightDescriptionTemplate(
        "broad pale beds scattered with shell impressions");
    addItemTemplate("Broad horizontal beds cross the quarry face. Shell "
        "fragments and fossil shapes mark the lighter layers, while thin "
        "calcite seams trace the breaks between them. Visitors can remove a "
        "small amount with a pick axe; an owner can assign a stonemason and "
        "foreman to work the site.");

    harvestableResource("limestone", 8,
        "/lib/instances/items/materials/stone/limestone.c",
        "The limestone face is chipped along its bedding planes.");
    harvestRequiresTool("limestone", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("limestone",
        "stone-quarry-limestone", "limestone", "stonemason", ([
            "reserve": 450,
            "output per cycle": 11,
            "capacity": 88,
            "cycle seconds": 55 * 60
        ]));
}
