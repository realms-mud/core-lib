//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("common kitchen garden");
    addAlias("kitchen garden");
    addDescriptionTemplate("a sheltered common kitchen garden");
    addNearDarkDescriptionTemplate("low shapes behind a windbreak");
    addLowLightDescriptionTemplate("small beds behind a woven hurdle");
    addDimLightDescriptionTemplate("a sheltered vegetable garden");
    addSomeLightDescriptionTemplate("common vegetable beds beside a nursery");
    addTimeOfDayDescription("dawn", ({ " beaded with dew" }));
    addTimeOfDayDescription("morning", ({ " freshly tended between its rows" }));
    addTimeOfDayDescription("noon", ({ " shaded along the windbreak" }));
    addTimeOfDayDescription("afternoon", ({ " warm in its sheltered corner" }));
    addTimeOfDayDescription("evening", ({ " quiet after the day's tending" }));
    addTimeOfDayDescription("dusk", ({ " darkening behind the hurdle" }));
    addTimeOfDayDescription("night", ({ " still in the sheltered common" }));
    addTimeOfDayDescription("midnight", ({ " resting beneath the sky" }));
    addItemTemplate("The town's surplus plot has low cabbages, tall "
        "kale, and a sunny bed of small pumpkins. A wooden board asks "
        "visitors to take only from these beds, keeping the nursery "
        "and household gardens untouched.");
    addSeasonDescription("spring", ({ " protected by woven windbreaks" }));
    addSeasonDescription("summer", ({ " crowded with broad green leaves" }));
    addSeasonDescription("autumn", ({ " bearing its last heavy produce" }));
    addSeasonDescription("winter", ({ " mulched around dormant beds" }));
    harvestableResource("cabbage", 4,
        "/lib/instances/items/food/plants/greens/cabbage.c",
        "garden beds with cut cabbage stalks and picked leaves",
        ({ "cabbages" }));
    enableCrewProductionForResourceWithSchedule("cabbage",
        "common-kitchen-garden", "garden-cabbage", "farmer", ([
            "reserve": 48,
            "output per cycle": 2,
            "capacity": 12,
            "cycle seconds": 8 * 60 * 60,
            "seasons": ({ "summer", "autumn" })
        ]));
    limitHarvestBySeason("cabbage", "summer");
    limitHarvestBySeason("cabbage", "autumn");
    harvestableResource("kale", 6,
        "/lib/instances/items/food/plants/greens/kale.c",
        "garden beds with cut cabbage stalks and picked leaves");
    enableCrewProductionForResourceWithSchedule("kale",
        "common-kitchen-garden", "garden-kale", "farmer", ([
            "reserve": 84,
            "output per cycle": 3,
            "capacity": 18,
            "cycle seconds": 6 * 60 * 60,
            "seasons": ({ "summer", "autumn" })
        ]));
    limitHarvestBySeason("kale", "summer");
    limitHarvestBySeason("kale", "autumn");
    harvestableResource("pumpkin", 3,
        "/lib/instances/items/food/plants/fruit/pumpkin.c",
        "a pumpkin bed with severed stalks between the trailing vines",
        ({ "pumpkins" }));
    enableCrewProductionForResourceWithSchedule("pumpkin",
        "common-kitchen-garden", "garden-pumpkin", "farmer", ([
            "reserve": 36,
            "output per cycle": 1,
            "capacity": 9,
            "cycle seconds": 16 * 60 * 60,
            "seasons": ({ "autumn" })
        ]));
    limitHarvestBySeason("pumpkin", "autumn");
}
