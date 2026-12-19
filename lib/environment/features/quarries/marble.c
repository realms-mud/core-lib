//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("veined marble quarry");

    addAdjectives(({
        "white marble swept through with grey veins",
        "rose marble marked by deep, curling bands",
        "polished-looking marble with cloudy mineral swirls"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a pale marble face crossed by dark flowing veins");
    addLowLightDescriptionTemplate(
        "marble with broad grey and rose-colored swirls");
    addDimLightDescriptionTemplate(
        "smooth calcite bands curling through pale stone");
    addSomeLightDescriptionTemplate(
        "veined marble whose pale surface catches the light");
    addItemTemplate("The dense stone has a smooth, crystalline break, "
        "crossed by grey and rose-colored veins. Its broad swirls bend through "
        "the face rather than following straight bedding. Visitors can remove "
        "a small amount with a pick axe; an owner can assign a stonemason and "
        "foreman to work the site.");

    harvestableResource("marble", 8,
        "/lib/instances/items/materials/stone/marble.c",
        "The new marble fracture follows a bright calcite vein.");
    harvestRequiresTool("marble", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("marble",
        "stone-quarry-marble", "marble", "stonemason", ([
            "reserve": 150,
            "output per cycle": 3,
            "capacity": 24,
            "cycle seconds": 100 * 60
        ]));
}
