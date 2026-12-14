//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/domains/trading/tradingPort.c";

private mapping persistedMarketStock = ([]);
private mapping persistedQuoteIds = ([]);
private object marketDataService = 0;
private string *scheduledMarketItems = ({});
private mapping scheduledMarketAdvances = ([]);

/////////////////////////////////////////////////////////////////////////////
public void setMarketDataServiceForTest(object service)
{
    marketDataService = service;
}

/////////////////////////////////////////////////////////////////////////////
public void setScheduledMarketItemsForTest(string *items)
{
    scheduledMarketItems = pointerp(items) ? items + ({}) : ({});
    scheduledMarketAdvances = ([]);
}

/////////////////////////////////////////////////////////////////////////////
public string *getScheduledLocalMarketItems()
{
    return scheduledMarketItems + ({});
}

/////////////////////////////////////////////////////////////////////////////
public mapping advanceLocalMarketSchedule(string commodity, int now,
    int maxPeriods)
{
    scheduledMarketAdvances[commodity] =
        member(scheduledMarketAdvances, commodity) ?
            scheduledMarketAdvances[commodity] + 1 : 1;
    return ([ "stock": 0, "target": 1, "budget": 0, "revision": 0 ]);
}

/////////////////////////////////////////////////////////////////////////////
public int scheduledMarketAdvancesForTest(string commodity)
{
    return member(scheduledMarketAdvances, commodity) ?
        scheduledMarketAdvances[commodity] : 0;
}

/////////////////////////////////////////////////////////////////////////////
public int settleLocalMarketQuoteForTest(string quoteId)
{
    return settleLocalMarketQuote(quoteId);
}

/////////////////////////////////////////////////////////////////////////////
protected object localMarketPersistenceService()
{
    return objectp(marketDataService) ? marketDataService : this_object();
}

/////////////////////////////////////////////////////////////////////////////
public mapping initializeLocalMarketStock(string portName,
    string commodity, int initialStock, int initialTarget,
    int initialBudget)
{
    string key = lower_case(portName) + ":" + lower_case(commodity);
    if (!member(persistedMarketStock, key))
    {
        persistedMarketStock[key] = ([
            "stock": initialStock,
            "target": initialTarget,
            "budget": initialBudget,
            "revision": 0
        ]);
    }
    return persistedMarketStock[key] + ([]);
}

/////////////////////////////////////////////////////////////////////////////
public mapping settleLocalMarketStock(string portName, string commodity,
    string quoteId, string action, int quantity, int total,
    int expectedRevision, int expectedStock, int expectedBudget, int target,
    int newStock, int newBudget)
{
    string key = lower_case(portName) + ":" + lower_case(commodity);
    mapping ret = ([]);
    if (member(persistedMarketStock, key))
    {
        mapping market = persistedMarketStock[key];
        int settled = 0;
        if (!member(persistedQuoteIds, quoteId) &&
            market["revision"] == expectedRevision &&
            market["stock"] == expectedStock &&
            market["budget"] == expectedBudget &&
            market["target"] == target && total > 0 &&
            member(({ "buy", "sell" }), action) >= 0 &&
            quantity > 0 && newStock == ((action == "buy") ?
                expectedStock - quantity : expectedStock + quantity) &&
            newBudget == ((action == "buy") ?
                expectedBudget + total : expectedBudget - total) &&
            newStock >= 0 && newStock <= market["target"] &&
            newBudget >= 0)
        {
            market["stock"] = newStock;
            market["budget"] = newBudget;
            market["revision"]++;
            persistedQuoteIds[quoteId] = 1;
            persistedMarketStock[key] = market;
            settled = 1;
        }
        ret = market + ([ "settled": settled ]);
    }
    return ret;
}
