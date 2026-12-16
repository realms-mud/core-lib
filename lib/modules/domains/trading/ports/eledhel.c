//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/domains/trading/tradingPort.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup() 
{
    setPortAnchor("/lib/modules/domains/trading/ports/eledhel.c");
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("the trading district of Eledhel");
    setAdditionalLongDescription("This is the bustling trading district of "
        "Eledhel, the capital city. Magnificent stone buildings house trading "
        "companies, banks, and warehouses. A large board displays current "
        "prices and trade opportunities. A covered passage leads west back "
        "into the market.");
    
    // Port configuration
    setPortName("Eledhel");
    setPortType("capital");
    
    // Specialties (cheaper here)
    addSpecialty("crystals", 0.7);       // 30% cheaper - capital magic
    addSpecialty("potions", 0.7);
    addSpecialty("weapons", 0.8);        // 20% cheaper - royal armories
    addSpecialty("books", 0.75);         // 25% cheaper - government surplus
    
    // Import needs (more expensive here)
    addImportNeed("food", 1.3);          // 30% markup - large population
    addImportNeed("materials", 1.25);    // 25% markup - high consumption
    addImportNeed("clothing", 1.2);      // 20% markup - luxury demand
    addImportNeed("textile", 1.2);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/food/plants/grains/wheat.c", 1.30,
        12, 20, 0, 1000000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/food/plants/grains/wheat.c", 1, 2, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/food/plants/fruit/apple.c", 1.30,
        10, 20, 0, 1000000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/food/plants/fruit/apple.c", 1, 2, 21600);
    string *capitalGoods = ({
        "/lib/instances/items/materials/crystal/quartz.c",
        "/lib/instances/items/potions/healing.c",
        "/lib/instances/items/books/book.c",
        "/lib/instances/items/weapons/swords/short-sword.c"
    });
    float *capitalFactors = ({ 0.7, 0.7, 0.75, 0.8 });
    int *capitalStocks = ({ 4, 2, 4, 2 });
    int *capitalTargets = ({ 10, 8, 10, 6 });
    for (int i = 0; i < sizeof(capitalGoods); i++)
    {
        configureLocalMarketItemWithSpreadAndBudget(capitalGoods[i],
            capitalFactors[i], capitalStocks[i], capitalTargets[i], 0,
            1000000, 250);
        configureLocalMarketSchedule(capitalGoods[i], 1, 1, 21600);
    }
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/materials/textile/silk.c", 1.20,
        3, 10, 0, 1000000, 250);
    configureLocalMarketSchedule(
        "/lib/instances/items/materials/textile/silk.c", 1, 2, 21600);
    configureLocalMarketItemWithSpreadAndBudget(
        "/lib/instances/items/materials/wood/oak.c", 0.85, 8, 10, 0,
        1000000, 250);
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
        configureLocalMarketItemWithSpreadAndBudget(item, 1.25, 6, 20, 0,
            1000000, 250);
        configureLocalMarketSchedule(item, 1, 2, 21600);
    }
    
    // Trade routes
    addTradeRoute("maritime", "Ethyl-Tirath", 6, ({ "pirates" }),
        "/lib/modules/factions/portAuthorities.c");
    addTradeRoute("maritime", "Minlach", 3, ({ "pirates" }));
    addTradeRoute("maritime", "argalach castle", 1, ({ "pirates" }));
    addTradeRoute("maritime", "Orothysse", 3);
    addTradeRoute("overland", "Hillgarath", 5, ({ "bandits" }));
    addTradeRoute("overland", "Naecis", 7, ({ "bandits" }));
    
    // Items - these will be in the room for players to interact with
    addObject("/lib/modules/domains/trading/priceBoard.c");
    
    addExit("west", "/areas/eledhel/southern-city/market/1x0.c");

    ::Setup();
}
