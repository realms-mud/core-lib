//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("splitting shale ledge");

    addAdjectives(({
        "dark shale arranged in thin brittle sheets",
        "grey shale flaking along close-set planes",
        "fissile shale striped with faint carbon bands"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "thin shale layers vanishing into a dark ledge");
    addLowLightDescriptionTemplate(
        "grey shale split into close, even sheets");
    addDimLightDescriptionTemplate(
        "brittle shale plates with narrow dark partings");
    addSomeLightDescriptionTemplate(
        "layered shale with its fine splitting planes exposed");
    addItemTemplate("The ledge is made of thin, brittle sheets that part "
        "with little warning. Dark seams and compressed layers repeat across "
        "the freshly exposed edge. Visitors can remove a small amount with a "
        "pick axe; an owner can assign a stonemason and foreman to work the "
        "site.");

    harvestableResource("shale", 8,
        "/lib/instances/items/materials/stone/shale.c",
        "The shale ledge is left with thin plates newly exposed.");
    harvestRequiresTool("shale", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("shale",
        "stone-quarry-shale", "shale", "stonemason", ([
            "reserve": 360,
            "output per cycle": 9,
            "capacity": 72,
            "cycle seconds": 40 * 60
        ]));
}
