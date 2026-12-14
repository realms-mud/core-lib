//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/trader.c";
inherit "/lib/core/events.c";

private mapping localMarketReceipts = ([]);

/////////////////////////////////////////////////////////////////////////////
public mapping queryLocalMarketSettlement(string quoteId)
{
    mapping ret = ([]);
    if (member(localMarketReceipts, quoteId))
    {
        ret = localMarketReceipts[quoteId] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping settleLocalMarketOrder(object port, string quoteId,
    string item, string action, int quantity, int total,
    int expectedRevision, int expectedStock, int expectedBudget, int target,
    int newStock, int newBudget)
{
    mapping ret = queryLocalMarketSettlement(quoteId);
    if (!sizeof(ret))
    {
        mapping market = port->settleLocalMarketStock(port->getPortName(),
            item, quoteId, action, quantity, total, expectedRevision,
            expectedStock, expectedBudget, target, newStock, newBudget);
        if (mappingp(market) && market["settled"])
        {
            ret = ([
                "settled": 1,
                "player": "hauling-test",
                "port": lower_case(port->getPortName()),
                "commodity": lower_case(item),
                "action": action,
                "quantity": quantity,
                "total": total,
                "stock": market["stock"],
                "target": market["target"],
                "revision": market["revision"],
                "old budget": expectedBudget,
                "budget": market["budget"]
            ]);
            localMarketReceipts[quoteId] = ret + ([]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void markLocalMarketSettlementUncertain(string quoteId)
{
}
