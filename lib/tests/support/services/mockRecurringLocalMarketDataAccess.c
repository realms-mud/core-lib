//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/core/thing.c";

private mapping markets = ([]);
private mapping receipts = ([]);
private int settlementCount = 0;

/////////////////////////////////////////////////////////////////////////////
private string marketKey(string portName, string commodity)
{
    return lower_case(portName) + ":" + lower_case(commodity);
}

/////////////////////////////////////////////////////////////////////////////
public void seedMarket(string portName, string commodity, mapping market)
{
    markets[marketKey(portName, commodity)] = market + ([]);
}

/////////////////////////////////////////////////////////////////////////////
public mapping queryMarket(string portName, string commodity)
{
    mapping ret = ([]);
    string key = marketKey(portName, commodity);
    if (member(markets, key))
    {
        ret = markets[key] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int querySettlementCount()
{
    return settlementCount;
}

/////////////////////////////////////////////////////////////////////////////
public mapping settleRecurringLocalMarketOrderForDueWork(
    mapping playerData, string portName, string commodity, string quoteId,
    string action, int quantity, int total, int expectedRevision,
    int expectedStock, int expectedBudget, int target, int newStock,
    int newBudget)
{
    mapping ret = ([]);
    string key = marketKey(portName, commodity);
    if (member(receipts, quoteId))
    {
        mapping prior = receipts[quoteId];
        mapping receipt = prior["receipt"];
        int replayMatches = receipt["player"] == playerData["name"] &&
            receipt["port"] == portName &&
            receipt["commodity"] == commodity &&
            receipt["action"] == action &&
            receipt["quantity"] == quantity && receipt["total"] == total &&
            prior["revision"] == expectedRevision &&
            prior["stock"] == expectedStock &&
            prior["budget"] == expectedBudget && prior["target"] == target;
        if (replayMatches)
        {
            ret = receipt + ([]);
            playerData["runtime domain revision"] =
                ret["runtime domain revision"];
        }
        else
        {
            ret["settled"] = 0;
        }
    }
    else if (member(markets, key))
    {
        mapping market = markets[key];
        int valid = market["revision"] == expectedRevision &&
            market["stock"] == expectedStock &&
            market["budget"] == expectedBudget &&
            market["target"] == target && quantity > 0 && total > 0 &&
            (action == "buy" || action == "sell") &&
            newStock == (action == "buy" ?
                expectedStock - quantity : expectedStock + quantity) &&
            newBudget == (action == "buy" ?
                expectedBudget + total : expectedBudget - total) &&
            newStock >= 0 && newStock <= target && newBudget >= 0;
        if (valid)
        {
            market["stock"] = newStock;
            market["budget"] = newBudget;
            market["revision"]++;
            markets[key] = market;
            playerData["runtime domain revision"]++;
            ret = ([
                "settled": 1,
                "player": playerData["name"],
                "port": portName,
                "commodity": commodity,
                "action": action,
                "quantity": quantity,
                "total": total,
                "stock": newStock,
                "target": target,
                "revision": market["revision"],
                "old budget": expectedBudget,
                "budget": newBudget,
                "runtime domain revision":
                    playerData["runtime domain revision"]
            ]);
            receipts[quoteId] = ([
                "receipt": ret + ([]),
                "revision": expectedRevision,
                "stock": expectedStock,
                "budget": expectedBudget,
                "target": target
            ]);
            settlementCount++;
        }
        else
        {
            ret["settled"] = 0;
        }
    }
    else
    {
        ret["settled"] = 0;
    }
    return ret;
}
