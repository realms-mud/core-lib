//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/domains/trading/tradingPort.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setPortAnchor("/lib/modules/domains/trading/ports/minlach.c");
    setTerrain("/lib/environment/terrain/sandy-shoreline.c");
    setShortDescription("the small port of Minlach");
    setAdditionalLongDescription(
        "Minlach is a modest coastal port nestled between Eledhel and "
        "Ethyl-Tirath. Its quiet docks and friendly local merchants make "
        "it a convenient stopover for coastal traders. A path from the "
        "cove's landing beach leads to the quay. It is three days north "
        "of Eledhel and three days south of Ethyl-Tirath."
    );

    // Port configuration
    setPortName("Minlach");
    setPortType("small");

    // Specialties (cheaper here)
    addSpecialty("food", 0.85);           // 15% cheaper - local produce
    addSpecialty("wood", 0.9);            // 10% cheaper - nearby forests

    // Import needs (more expensive here)
    addImportNeed("spices", 1.2);         // 20% markup - limited access
    addImportNeed("clothing", 1.15);     // 15% markup - small market
    addImportNeed("textile", 1.15);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/food/plants/grains/wheat.c", 0.85,
        10, 16, 0, 500000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/food/plants/grains/wheat.c", 2, 1, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/food/plants/fruit/apple.c", 0.85,
        8, 12, 0, 500000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/food/plants/fruit/apple.c", 2, 1, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/food/plants/fruit/black-peppercorn.c", 1.20,
        3, 10, 0, 500000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/food/plants/fruit/black-peppercorn.c",
        1, 2, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/materials/textile/silk.c", 1.15,
        2, 8, 0, 500000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/materials/textile/silk.c", 1, 2, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/materials/wood/oak.c", 0.9, 8, 10, 0,
        500000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/materials/wood/oak.c", 1, 2, 21600);
    string *metalCommodities = ({
        "/lib/instances/items/materials/metal-ores/iron.c",
        "/lib/instances/items/materials/metal-ores/copper.c",
        "/lib/instances/items/materials/metal-ores/tin.c",
        "/lib/instances/items/materials/stone/coal.c"
    });
    foreach (string item in metalCommodities)
    {
        configureLocalMarketItemWithSpreadAndBudget(item, 1.0, 6, 20, 0,
            500000, 250);
        configureLocalMarketSchedule(item, 1, 2, 21600);
    }

    // Trade routes
    addTradeRoute("maritime", "Eledhel", 3, ({ "pirates" }));
    addTradeRoute("maritime", "Ethyl-Tirath", 3, ({ "pirates" }));
    addTradeRoute("maritime", "argalach castle", 3, ({ "pirates" }));
    addTradeRoute("maritime", "Adurin", 8);

    addObject("/lib/modules/domains/trading/priceBoard.c");
    addExit("south", "/areas/minlach/shore/1x3.c");

    ::Setup();
}
