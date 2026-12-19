//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("blue-grey slate quarry");

    addAdjectives(({
        "blue-grey slate cleaved into broad flat sheets",
        "fine slate with a soft sheen along its planes",
        "dark slate slabs marked by straight cleavage lines"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "flat slate layers with a muted blue-grey cast");
    addLowLightDescriptionTemplate(
        "broad slate sheets split by straight cleavage lines");
    addDimLightDescriptionTemplate(
        "fine-grained slate with a subdued silvery sheen");
    addSomeLightDescriptionTemplate(
        "blue-grey slate opening in smooth, flat planes");
    addItemTemplate("Fine-grained slate splits along broad, straight planes. "
        "Several slabs still lie close to the face, their edges neat and their "
        "surfaces faintly reflective. Visitors can remove a small amount with "
        "a pick axe; an owner can assign a stonemason and foreman to work "
        "the site.");

    harvestableResource("slate", 8,
        "/lib/instances/items/materials/stone/slate.c",
        "The slate face is scored with a fresh, straight cleavage.");
    harvestRequiresTool("slate", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("slate",
        "stone-quarry-slate", "slate", "stonemason", ([
            "reserve": 420,
            "output per cycle": 10,
            "capacity": 80,
            "cycle seconds": 45 * 60
        ]));
}
