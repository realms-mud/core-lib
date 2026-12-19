//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("fossil chalk face");

    addAdjectives(({
        "soft white chalk freckled with tiny shell marks",
        "pale chalk bands softened by rain",
        "powdery limestone with scattered fossil impressions"
    }));
    addDescriptionTemplate("a ##Adjective##");
    addNearDarkDescriptionTemplate(
        "a pale chalk wall softened into a dim outline");
    addLowLightDescriptionTemplate(
        "white chalk with small shell-shaped marks");
    addDimLightDescriptionTemplate(
        "powdery chalk bands and shallow fossil traces");
    addSomeLightDescriptionTemplate(
        "soft white chalk, bright with tiny fossil impressions");
    addItemTemplate("The chalk breaks into pale, powdery layers. Small "
        "shell impressions and faint marine traces are pressed into the clean "
        "surfaces. Visitors can remove a small amount with a pick axe; an "
        "owner can assign a stonemason and foreman to work the site.");

    harvestableResource("chalk", 8,
        "/lib/instances/items/materials/stone/chalk.c",
        "Fresh chalk leaves a pale powder on the fractured face.");
    harvestRequiresTool("chalk", ([ "blueprint": "pick axe" ]));
    enableCrewProductionForResourceWithSchedule("chalk",
        "stone-quarry-chalk", "chalk", "stonemason", ([
            "reserve": 600,
            "output per cycle": 16,
            "capacity": 128,
            "cycle seconds": 30 * 60
        ]));
}
