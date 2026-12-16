//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private int localMarketReceiptMatchesQuote(mapping receipt, object port,
    mapping quote)
{
    int ret = mappingp(receipt) && mappingp(quote) &&
        member(receipt, "settled") && receipt["settled"] &&
        stringp(receipt["port"]) && stringp(receipt["commodity"]) &&
        stringp(receipt["action"]) &&
        lower_case(receipt["port"]) == lower_case(port->getPortName()) &&
        lower_case(receipt["commodity"]) == lower_case(quote["item"]) &&
        receipt["action"] == quote["action"] &&
        receipt["quantity"] == quote["quantity"] &&
        receipt["total"] == quote["total"] &&
        member(receipt, "old budget") &&
        intp(receipt["old budget"]) && receipt["old budget"] >= 0 &&
        member(receipt, "budget") &&
        intp(receipt["budget"]) && receipt["budget"] >= 0 &&
        receipt["old budget"] == quote["budget"] &&
        receipt["budget"] == ((quote["action"] == "buy") ?
            quote["budget"] + quote["total"] :
            quote["budget"] - quote["total"]);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int validLocalMarketQuote(mapping quote)
{
    return mappingp(quote) && sizeof(quote) &&
        member(quote, "current") && quote["current"] &&
        stringp(quote["item"]) && stringp(quote["action"]) &&
        member(({ "buy", "sell" }), quote["action"]) >= 0 &&
        intp(quote["quantity"]) && quote["quantity"] > 0 &&
        intp(quote["total"]) && quote["total"] > 0 &&
        intp(quote["budget"]) && quote["budget"] >= 0 &&
        intp(quote["stock"]) && quote["stock"] >= 0 &&
        intp(quote["target"]) && quote["target"] > 0 &&
        quote["stock"] <= quote["target"] &&
        (quote["action"] != "buy" ||
            quote["quantity"] <= quote["stock"]) &&
        (quote["action"] != "sell" ||
            (quote["quantity"] <= quote["target"] - quote["stock"] &&
                quote["total"] <= quote["budget"])) &&
        intp(quote["revision"]) && quote["revision"] >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private int vehicleHasHaulingQuote(object user, object target,
    mapping quote)
{
    int ret = 1;
    object travel = getService("travel");
    if (getService("holdingFleetDispatch")->
        isVehicleLockedForDispatch(user, target))
    {
        ret = 0;
    }
    else if (objectp(travel) &&
        travel->isVehicleOnPendingJourney(user, target))
    {
        ret = 0;
        if (function_exists("getTravelJourneyState", user))
        {
            mapping journey = user->getTravelJourneyState();
            mapping order = mappingp(journey["hauling order"]) ?
                journey["hauling order"] : ([]);
            ret = quote["action"] == "sell" &&
                order["status"] == "settling" &&
                order["quote id"] == quote["id"] &&
                order["item"] == quote["item"] &&
                order["pending quantity"] == quote["quantity"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int validLocalMarketTarget(object user, object target, int quantity,
    object *vehicles, mapping quote)
{
    int ret = objectp(target) && member(vehicles, target) >= 0 &&
        quantity > 0 && vehicleHasHaulingQuote(user, target, quote);
    if (ret && quote["action"] == "buy")
    {
        ret = function_exists("getFreeSpace", target) &&
            function_exists("getCargoQuantity", target) &&
            function_exists("addCargo", target) &&
            function_exists("removeCargo", target) &&
            target->getFreeSpace() >= quantity;
    }
    else if (ret && quote["action"] == "sell")
    {
        ret = function_exists("getCargoQuantity", target) &&
            function_exists("removeCargo", target) &&
            function_exists("addCargo", target) &&
            target->getCargoQuantity(quote["item"]) >= quantity;
    }
    else
    {
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping buildLocalMarketApplications(object user, object port,
    mapping quote, mapping allocationMap)
{
    mapping ret = ([ "applications": ({}), "units": 0, "failure": 0 ]);
    object *vehicles = user->getVehiclesAtLocation(port->getPortName());
    foreach (string targetName in m_indices(allocationMap))
    {
        mapping entry = allocationMap[targetName];
        object target = mappingp(entry) ? entry["object"] : 0;
        int quantity = mappingp(entry) ? entry["quantity"] : 0;
        if (!validLocalMarketTarget(user, target, quantity, vehicles, quote))
        {
            ret["failure"] = sprintf("The allocation for '%s' is no longer "
                "available at this port.", targetName);
        }
        else
        {
            ret["units"] += quantity;
            ret["applications"] += ({ ([
                "target": target,
                "quantity": quantity,
                "starting cargo": target->getCargoQuantity(quote["item"])
            ]) });
        }
    }
    if (!ret["failure"] && ret["units"] != quote["quantity"])
    {
        ret["failure"] = "The allocation does not match the quoted quantity.";
    }
    if (!ret["failure"] && quote["action"] == "buy" &&
        this_object()->getTradingCash(user) < quote["total"])
    {
        ret["failure"] = "You no longer have enough gold for this order.";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int applyLocalMarketCargo(mapping *applications, mapping quote)
{
    int ret = 1;
    foreach (mapping application in applications)
    {
        if (ret)
        {
            object target = application["target"];
            int changed = 0;
            mixed changeError = 0;
            if (quote["action"] == "buy")
            {
                changeError = catch(changed =
                    target->addCargo(quote["item"],
                        application["quantity"]); nolog);
            }
            else
            {
                changeError = catch(changed =
                    target->removeCargo(quote["item"],
                        application["quantity"]); nolog);
            }
            ret = !changeError && changed;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping persistLocalMarketOrder(object user, object port,
    string quoteId, mapping quote)
{
    mapping ret = ([ "settlement": ([]), "failure": 0, "uncertain": 0 ]);
    mixed saveError = catch(ret["settlement"] =
        user->settleLocalMarketOrder(port, quoteId, quote["item"],
            quote["action"], quote["quantity"], quote["total"],
            quote["revision"], quote["stock"], quote["budget"],
            quote["target"],
            quote["action"] == "buy" ?
                quote["stock"] - quote["quantity"] :
                quote["stock"] + quote["quantity"],
            quote["action"] == "buy" ?
                quote["budget"] + quote["total"] :
                quote["budget"] - quote["total"]); nolog);
    if (saveError ||
        !localMarketReceiptMatchesQuote(ret["settlement"], port, quote))
    {
        mixed queryError = catch(ret["settlement"] =
            user->queryLocalMarketSettlement(quoteId); nolog);
        if (queryError)
        {
            ret["failure"] = 1;
            ret["uncertain"] = 1;
        }
        else if (!localMarketReceiptMatchesQuote(ret["settlement"], port,
            quote))
        {
            ret["failure"] = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int rollbackLocalMarketOrder(object user, string quoteId,
    mapping quote, mapping *applications, int startingCash,
    int startingExperience)
{
    int ret = 1;
    foreach (mapping application in applications)
    {
        object target = application["target"];
        int difference = target->getCargoQuantity(quote["item"]) -
            application["starting cargo"];
        if (difference > 0)
        {
            mixed error = catch(
                target->removeCargo(quote["item"], difference); nolog);
            if (error) ret = 0;
        }
        else if (difference < 0)
        {
            mixed error = catch(
                target->addCargo(quote["item"], -difference); nolog);
            if (error) ret = 0;
        }
    }
    mixed cashError = catch(user->addCash(startingCash -
        this_object()->getTradingCash(user)); nolog);
    if (cashError) ret = 0;
    if (function_exists("setTradingExperience", user))
    {
        mixed experienceError = catch(
            user->setTradingExperience(startingExperience); nolog);
        if (experienceError) ret = 0;
    }
    if (!ret)
    {
        user->markLocalMarketSettlementUncertain(quoteId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping persistAndApplyLocalMarketOrder(object user, object port,
    string quoteId, mapping quote)
{
    mapping ret = ([ "failure": 0, "rollback": 1 ]);
    mapping persisted = persistLocalMarketOrder(user, port, quoteId, quote);
    if (persisted["uncertain"])
    {
        user->markLocalMarketSettlementUncertain(quoteId);
        ret["rollback"] = 0;
        ret["failure"] = "The market order outcome is unknown. Its receipt "
            "could not be checked; reconnect before saving or retrying.";
    }
    else if (persisted["failure"])
    {
        ret["failure"] = "The market order could not be completed; no items "
            "or gold were transferred.";
    }
    else
    {
        mapping settlement = persisted["settlement"];
        settlement["item"] = quote["item"];
        settlement["port"] = port->getPortName();
        if (!port->applyLocalMarketSettlement(settlement))
        {
            ret["rollback"] = 0;
            ret["failure"] = "The market order was committed, but its "
                "market view could not be refreshed.";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping settleLocalMarketState(object user, object port,
    string quoteId, mapping quote, int units)
{
    mapping ret = ([ "failure": 0, "rollback": 1 ]);
    mixed stateError = catch(user->addCash(quote["action"] == "buy" ?
        -quote["total"] : quote["total"]); nolog);
    if (!stateError && quote["action"] == "buy")
    {
        stateError = catch(this_object()->addTradingExperience(user, units);
            nolog);
    }
    if (stateError)
    {
        ret["failure"] = "The market order could not stage its cash or "
            "experience changes.";
    }
    if (!stringp(ret["failure"]))
    {
        ret = persistAndApplyLocalMarketOrder(user, port, quoteId, quote);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string processLocalMarketFailure(object user, string quoteId,
    mapping quote,
    mapping *applications,
    int startingCash, int startingExperience, string failure,
    int shouldRollback)
{
    if (stringp(failure) && shouldRollback &&
        !rollbackLocalMarketOrder(user, quoteId, quote, applications,
            startingCash, startingExperience))
    {
        failure = "The market order failed and rollback was incomplete. "
            "Reconnect before saving or retrying.";
    }
    return failure;
}

/////////////////////////////////////////////////////////////////////////////
private mapping recoverSettledLocalMarketOrder(object user, object port,
    string quoteId)
{
    mapping ret = ([ "result": 0, "failure": 0, "settlement": ([]) ]);
    mapping receipt = ([]);
    mixed queryError = catch(receipt =
        user->queryLocalMarketSettlement(quoteId); nolog);
    if (queryError)
    {
        ret["failure"] = "The market could not verify the durable order "
            "receipt.";
    }
    else if (mappingp(receipt) && receipt["settled"] &&
        stringp(receipt["port"]) &&
        lower_case(receipt["port"]) == lower_case(port->getPortName()))
    {
        receipt["item"] = receipt["commodity"];
        ret["result"] = port->applyLocalMarketSettlement(receipt);
        ret["settlement"] = ret["result"] ? receipt : ([]);
        if (!ret["result"])
        {
            ret["failure"] = "The completed market order could not refresh "
                "the market view.";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping prepareLocalMarketOrder(object user, object port,
    string quoteId, mapping allocationMap)
{
    mapping ret = ([ "failure": 0, "quote": ([]),
        "applications": ({}), "units": 0 ]);
    mapping applicationData = ([]);
    if (!mappingp(allocationMap) || !sizeof(allocationMap) ||
        !function_exists("getVehiclesAtLocation", user) ||
        !function_exists("queryLocalMarketQuote", port))
    {
        ret["failure"] = "The market order is no longer valid.";
    }
    if (!stringp(ret["failure"]))
    {
        ret["quote"] = port->queryLocalMarketQuote(quoteId);
        if (!validLocalMarketQuote(ret["quote"]))
        {
            ret["failure"] = "The market quote is stale or has already been "
                "used.";
        }
    }
    if (!stringp(ret["failure"]))
    {
        applicationData = buildLocalMarketApplications(user, port,
            ret["quote"], allocationMap);
        ret["applications"] = applicationData["applications"];
        ret["units"] = applicationData["units"];
        ret["failure"] = applicationData["failure"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping executeLocalMarketOrder(object user, object port,
    string quoteId, mapping plan)
{
    mapping ret = ([ "result": 0, "failure": 0, "settlement": ([]) ]);
    mapping quote = plan["quote"];
    mapping *applications = plan["applications"];
    int startingCash = this_object()->getTradingCash(user);
    int startingExperience =
        function_exists("getTradingExperience", user) ?
            user->getTradingExperience() : 0;
    string failure = 0;
    int shouldRollback = 1;

    if (!applyLocalMarketCargo(applications, quote))
    {
        failure = "The market order could not be completed; no items or gold "
            "were transferred.";
    }
    else
    {
        mapping settlement = settleLocalMarketState(user, port, quoteId,
            quote, plan["units"]);
        failure = settlement["failure"];
        shouldRollback = settlement["rollback"];
        if (!stringp(failure))
        {
            ret["result"] = 1;
        }
    }
    ret["failure"] = processLocalMarketFailure(user, quoteId, quote,
        applications, startingCash, startingExperience, failure,
        shouldRollback);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processLocalMarketOrder(object user, object port,
    string quoteId, mapping allocationMap)
{
    int result = 0;
    string failure = 0;
    string color = objectp(user) ? user->colorConfiguration() : "none";
    if (!objectp(user) || !objectp(port) ||
        !function_exists("isPort", port) || !port->isPort() ||
        !stringp(quoteId) || !sizeof(quoteId) ||
        !function_exists("queryLocalMarketSettlement", user) ||
        !function_exists("settleLocalMarketOrder", user) ||
        !function_exists("markLocalMarketSettlementUncertain", user) ||
        !function_exists("applyLocalMarketSettlement", port))
    {
        failure = "The market order is no longer valid.";
    }
    if (!stringp(failure))
    {
        mapping recovered = recoverSettledLocalMarketOrder(user, port,
            quoteId);
        result = recovered["result"];
        failure = recovered["failure"];
    }
    if (!result && !stringp(failure))
    {
        mapping plan = prepareLocalMarketOrder(user, port, quoteId,
            allocationMap);
        failure = plan["failure"];
        if (!stringp(failure))
        {
            mapping outcome = executeLocalMarketOrder(user, port, quoteId,
                plan);
            result = outcome["result"];
            failure = outcome["failure"];
        }
    }
    if (!result && objectp(user))
    {
        object config = getService("configuration");
        tell_object(user, config->decorate(failure, "failure", "selector",
            color));
    }
    if (result)
    {
        catch(user->notifyCustomEvent("onTradeOrderSettled"); nolog);
    }
    return result;
}
