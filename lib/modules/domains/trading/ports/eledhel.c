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
    addSpecialty("magical", 0.7);        // 30% cheaper - capital magic
    addSpecialty("weapons", 0.8);        // 20% cheaper - royal armories
    addSpecialty("administrative", 0.75); // 25% cheaper - government surplus
    
    // Import needs (more expensive here)
    addImportNeed("food", 1.3);          // 30% markup - large population
    addImportNeed("materials", 1.25);    // 25% markup - high consumption
    addImportNeed("textiles", 1.2);      // 20% markup - luxury demand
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
    addTradeRoute("maritime", "Ethyl-Tirath", 6);
    addTradeRoute("maritime", "Minlach", 3);
    addTradeRoute("maritime", "Orothysse", 3);
    addTradeRoute("overland", "Hillgarath", 5);
    addTradeRoute("overland", "Naecis", 7);
    
    // Items - these will be in the room for players to interact with
    addObject("/lib/modules/domains/trading/priceBoard.c");
    
    addExit("west", "/areas/eledhel/southern-city/market/1x0.c");

    ::Setup();
}
