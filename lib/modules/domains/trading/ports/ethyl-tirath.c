//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/domains/trading/tradingPort.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup() 
{
    setPortAnchor("/lib/modules/domains/trading/ports/ethyl-tirath.c");
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("the major port of Ethyl-Tirath");
    setAdditionalLongDescription(
        "Ethyl-Tirath is a bustling major port city on the northern coast, serving as a vital hub "
        "for maritime trade between the southern and northern regions. Its expansive docks are "
        "filled with ships from distant lands, and the city is renowned for its vibrant markets, "
        "diverse population, and strategic importance. Ethyl-Tirath lies 6 days north of Eledhel "
        "and 2 days south of Adurin."
    );

    // Port configuration
    setPortName("Ethyl-Tirath");
    setPortType("major");

    // Specialties (cheaper here)
    addSpecialty("spices", 0.8);         // 20% cheaper - trade crossroads
    addSpecialty("clothing", 0.85);     // 15% cheaper - weaving industry
    addSpecialty("textile", 0.85);

    // Import needs (more expensive here)
    addImportNeed("wood", 1.2);          // 20% markup - high demand for shipbuilding
    addImportNeed("weapons", 1.15);      // 15% markup - strategic location
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/food/plants/fruit/black-peppercorn.c", 0.80,
        5, 12, 0, 1000000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/food/plants/fruit/black-peppercorn.c",
        2, 1, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/materials/textile/silk.c", 0.85,
        8, 14, 0, 1000000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/materials/textile/silk.c", 1, 1, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/weapons/swords/short-sword.c", 1.15,
        2, 8, 0, 1000000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/weapons/swords/short-sword.c", 1, 2, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/materials/wood/oak.c", 1.20, 8, 10, 2903,
        1000000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/materials/wood/oak.c", 2, 1, 21600);
    string *metalCommodities = ({
        "/lib/instances/items/materials/metal-ores/iron.c",
        "/lib/instances/items/materials/metal-ores/copper.c",
        "/lib/instances/items/materials/metal-ores/tin.c",
        "/lib/instances/items/materials/stone/coal.c"
    });
    foreach (string item in metalCommodities)
    {
        configureLocalMarketItemWithSpreadAndBudget(item, 1.0, 20, 30, 0,
            1000000, 250);
        configureLocalMarketSchedule(item, 2, 1, 21600);
    }

    // Trade routes
    addTradeRoute("maritime", "Eledhel", 6, ({ "pirates" }),
        "/lib/modules/factions/portAuthorities.c");
    addTradeRoute("maritime", "Adurin", 2);
    addTradeRoute("maritime", "Minlach", 3, ({ "pirates" }));
    addTradeRoute("maritime", "argalach castle", 6, ({ "pirates" }));

    addObject("/lib/modules/domains/trading/priceBoard.c");
    addExit("west", "/areas/ethyl-tirath/city/port-office/0x1.c");

    ::Setup();
}
