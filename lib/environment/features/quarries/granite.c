//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("speckled granite quarry face");

    addAdjectives(({
        "grey granite flecked with pink feldspar",
        "coarse granite threaded with bright quartz",
        "salt-and-pepper granite crossed by mica glints"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a coarse granite face with a few pale mineral flecks");
    addLowLightDescriptionTemplate(
        "grey granite dotted with lighter crystal grains");
    addDimLightDescriptionTemplate(
        "quartz and feldspar glinting through dark mica");
    addSomeLightDescriptionTemplate(
        "speckled granite with pink, white, and black crystals");
    addItemTemplate("Large interlocking grains of quartz, feldspar, and mica "
        "give the face its speckled look. Pink crystals stand out from the "
        "cool grey stone. Visitors can remove a small amount with a pick axe; "
        "an owner can assign a stonemason and foreman to work the site.");

    harvestableResource("granite", 8,
        "/lib/instances/items/materials/stone/granite.c",
        "The split granite reveals bright grains of quartz.");
    harvestRequiresTool("granite", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("granite",
        "stone-quarry-granite", "granite", "stonemason", ([
            "reserve": 180,
            "output per cycle": 4,
            "capacity": 32,
            "cycle seconds": 90 * 60
        ]));
}
