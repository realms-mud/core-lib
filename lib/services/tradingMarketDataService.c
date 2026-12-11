//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/secure/dataServices/dataService.c";

/////////////////////////////////////////////////////////////////////////////
public mapping initializeLocalMarketStock(string portName,
    string commodity, int initialStock, int initialTarget,
    int initialBudget)
{
    mapping ret = ([]);
    mixed result = 0;
    mixed failure = 0;
    string query = "";
    int dbHandle = 0;

    if (stringp(portName) && sizeof(portName) > 0 &&
        sizeof(portName) <= 128 && stringp(commodity) &&
        sizeof(commodity) > 0 && sizeof(commodity) <= 256 &&
        initialStock >= 0 && initialTarget > 0 &&
        initialStock <= initialTarget && initialBudget >= 0)
    {
        portName = lower_case(portName);
        commodity = lower_case(commodity);
        dbHandle = connect();

        if (dbHandle)
        {
            query = sprintf(
                "call initializeLocalMarketStock('%s','%s',%d,%d,%d);",
                sanitizeString(portName), sanitizeString(commodity),
                initialStock, initialTarget, initialBudget);
            failure = catch(db_exec(dbHandle, query); nolog);
            if (!failure && db_error(dbHandle))
            {
                failure = db_error(dbHandle);
            }
            if (!failure)
            {
                failure = catch(result = db_fetch(dbHandle); nolog);
                if (!failure && (!result || db_error(dbHandle)))
                {
                    failure = db_error(dbHandle);
                }
            }

            disconnect(dbHandle);
        }
        else
        {
            failure = "Database connection failed";
        }

        if (failure)
        {
            raise_error(sprintf("Could not initialize local market stock "
                "for %s/%s: %O\n", portName, commodity, failure));
        }

        if (result && sizeof(result) >= 4 &&
            to_int(result[0]) >= 0 && to_int(result[1]) > 0 &&
            to_int(result[0]) <= to_int(result[1]) &&
            to_int(result[2]) >= 0 && to_int(result[3]) >= 0)
        {
            ret = ([
                "stock": to_int(result[0]),
                "target": to_int(result[1]),
                "budget": to_int(result[2]),
                "revision": to_int(result[3])
            ]);
        }
    }

    if (!sizeof(ret))
    {
        raise_error("Local market stock initialization returned invalid "
            "data.\n");
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping settleLocalMarketStock(string portName, string commodity,
    string quoteId, string action, int quantity, int total,
    int expectedRevision, int expectedStock, int expectedBudget, int target,
    int newStock, int newBudget)
{
    mapping ret = ([]);
    mixed result = 0;
    mixed failure = 0;
    string query = "";
    int dbHandle = 0;

    if (stringp(portName) && sizeof(portName) > 0 &&
        sizeof(portName) <= 128 && stringp(commodity) &&
        sizeof(commodity) > 0 && sizeof(commodity) <= 256 &&
        stringp(quoteId) && sizeof(quoteId) > 0 &&
        sizeof(quoteId) <= 512 &&
        stringp(action) && member(({ "buy", "sell" }), action) >= 0 &&
        quantity > 0 && total > 0 &&
        expectedRevision >= 0 && expectedStock >= 0 &&
        expectedBudget >= 0 && target > 0 && newStock >= 0 &&
        newBudget >= 0)
    {
        portName = lower_case(portName);
        commodity = lower_case(commodity);
        quoteId = lower_case(quoteId);
        dbHandle = connect();

        if (dbHandle)
        {
            query = sprintf("call settleLocalMarketStock("
                "'%s','%s','%s','%s',%d,%d,%d,%d,%d,%d,%d,%d);",
                sanitizeString(portName), sanitizeString(commodity),
                sanitizeString(quoteId), sanitizeString(action), quantity,
                total, expectedRevision, expectedStock, expectedBudget,
                target, newStock, newBudget);
            failure = catch(db_exec(dbHandle, query); nolog);
            if (!failure && db_error(dbHandle))
            {
                failure = db_error(dbHandle);
            }
            if (!failure)
            {
                failure = catch(result = db_fetch(dbHandle); nolog);
                if (!failure && (!result || sizeof(result) < 5 ||
                    db_error(dbHandle)))
                {
                    failure = db_error(dbHandle);
                }
            }

            disconnect(dbHandle);
        }
        else
        {
            failure = "Database connection failed";
        }

        if (failure)
        {
            raise_error(sprintf("Could not settle local market stock for "
                "%s/%s: %O\n", portName, commodity, failure));
        }

        if (result && sizeof(result) >= 5 &&
            member(({ 0, 1 }), to_int(result[0])) >= 0 &&
            to_int(result[1]) >= 0 && to_int(result[2]) > 0 &&
            to_int(result[1]) <= to_int(result[2]) &&
            to_int(result[3]) >= 0 && to_int(result[4]) >= 0)
        {
            ret = ([
                "settled": to_int(result[0]),
                "stock": to_int(result[1]),
                "target": to_int(result[2]),
                "budget": to_int(result[3]),
                "revision": to_int(result[4])
            ]);
        }
    }

    return ret;
}
