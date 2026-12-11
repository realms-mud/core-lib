//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private mapping findContractDeliverySource(object user, string contractId,
    string sourcePort)
{
    mapping ret = ([ "source": 0, "ambiguous": 0 ]);
    object tradingService = this_object();
    foreach (object port in tradingService->getAvailablePorts())
    {
        if (objectp(port) && function_exists("deliverContract", port))
        {
            if (stringp(sourcePort) &&
                function_exists("getPortName", port) &&
                lower_case(port->getPortName()) == lower_case(sourcePort))
            {
                ret["source"] = port;
            }
            else if (!stringp(sourcePort) &&
                function_exists("hasAcceptedContract", port) &&
                port->hasAcceptedContract(user->RealName(), contractId))
            {
                if (objectp(ret["source"]))
                {
                    ret["ambiguous"] = 1;
                }
                else
                {
                    ret["source"] = port;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping captureContractCargo(object vehicle, string itemType)
{
    mapping ret = ([ "cargo": ([]), "signature": "" ]);
    object tradingService = this_object();
    string *blueprints = tradingService->getItemListForType(itemType);
    blueprints = sort_array(blueprints, (: $1 < $2 :));
    foreach (string blueprint in blueprints)
    {
        int quantity = vehicle->getCargoQuantity(blueprint);
        ret["signature"] += sprintf("%d,", quantity);
        if (quantity > 0)
        {
            ret["cargo"][blueprint] = quantity;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int contractDeliveryReceiptMatches(mapping receipt, object user,
    string contractId, int previousDelivered, int deliveredQuantity,
    int resultingDelivered, int reward, int closed)
{
    return mappingp(receipt) && member(receipt, "settled") &&
        receipt["settled"] && objectp(user) &&
        function_exists("RealName", user) &&
        stringp(receipt["player"]) && stringp(receipt["contract id"]) &&
        lower_case(receipt["player"]) == lower_case(user->RealName()) &&
        lower_case(receipt["contract id"]) == lower_case(contractId) &&
        to_int(receipt["previous delivered"]) == previousDelivered &&
        to_int(receipt["delivered quantity"]) == deliveredQuantity &&
        to_int(receipt["resulting delivered"]) == resultingDelivered &&
        to_int(receipt["reward"]) == reward &&
        to_int(receipt["closed"]) == closed;
}

/////////////////////////////////////////////////////////////////////////////
private int restoreContractCargo(object vehicle, string itemType,
    mapping previousCargo)
{
    int ret = 1;
    object tradingService = this_object();
    foreach (string blueprint in
        tradingService->getItemListForType(itemType))
    {
        int previous = to_int(previousCargo[blueprint]);
        int current = vehicle->getCargoQuantity(blueprint);
        if (current < previous)
        {
            if (!vehicle->addCargo(blueprint, previous - current))
            {
                ret = 0;
            }
        }
        else if (current > previous)
        {
            if (!vehicle->removeCargo(blueprint, current - previous))
            {
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int restoreContractDeliveryState(object user, string contractId,
    mapping context, int restoreReward)
{
    int ret = 1;
    mapping active = user->getActiveContracts();
    if (mappingp(active) && member(active, contractId))
    {
        ret = user->setActiveContract(contractId, context["contract"]);
    }
    else
    {
        ret = user->acceptContract(contractId, context["contract"]);
    }
    ret &&= restoreContractCargo(context["vehicle"],
        context["contract"]["item type"], context["cargo"]);

    if (restoreReward)
    {
        object tradingService = this_object();
        user->addCash(context["cash"] - tradingService->getTradingCash(user));
        user->setTradingExperience(context["experience"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void markContractDeliveryUncertain(object user, string operationId)
{
    if (objectp(user) && stringp(operationId) &&
        function_exists("markContractDeliveryUncertain", user))
    {
        user->markContractDeliveryUncertain(operationId);
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping queryContractDeliveryReceipt(object user, string operationId,
    mapping quote)
{
    mapping ret = ([ "receipt": ([]), "failed": 0, "uncertain": 0 ]);
    mixed queryError = catch(ret["receipt"] =
        user->queryContractDeliverySettlement(operationId); nolog);
    if (queryError)
    {
        ret["failed"] = 1;
        ret["uncertain"] = 1;
    }
    else if (!contractDeliveryReceiptMatches(ret["receipt"], user,
        quote["contract id"], quote["previous delivered"],
        quote["delivered quantity"], quote["resulting delivered"],
        quote["reward"], quote["closed"]))
    {
        ret["failed"] = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping settleContractDeliveryReceipt(object user, string operationId,
    string contractId, mapping quote)
{
    mapping ret = ([ "receipt": ([]), "failed": 0, "uncertain": 0 ]);
    mixed saveError = catch(ret["receipt"] =
        user->settleContractDelivery(operationId, contractId,
            quote["previous delivered"], quote["delivered quantity"],
            quote["resulting delivered"], quote["reward"],
            quote["closed"]); nolog);

    if (saveError || !contractDeliveryReceiptMatches(ret["receipt"], user,
        contractId, quote["previous delivered"],
        quote["delivered quantity"], quote["resulting delivered"],
        quote["reward"], quote["closed"]))
    {
        ret = queryContractDeliveryReceipt(user, operationId, quote);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string contractDeliveryOperationId(object user, string contractId,
    int previousDelivered, int delivered, string signature)
{
    return sprintf("contract-delivery:%s:%s:%d:%d:%s",
        lower_case(user->RealName()), lower_case(contractId),
        previousDelivered, delivered, signature);
}

/////////////////////////////////////////////////////////////////////////////
private int applyContractDeliveryReward(object user, string contractId,
    int closed, int reward)
{
    int ret = 1;
    if (closed)
    {
        if (user->completeContract(contractId))
        {
            object tradingService = this_object();
            user->addCash(reward);
            tradingService->addTradingExperience(user, 50);
        }
        else
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping deliveryReceiptValues(string contractId, mapping context,
    mapping updated, int delivered)
{
    int resulting = to_int(updated["delivered"]);
    int closed = resulting >= to_int(updated["quantity"]);
    return ([
        "contract id": contractId,
        "previous delivered": context["delivered"],
        "delivered quantity": delivered,
        "resulting delivered": resulting,
        "reward": closed ? to_int(updated["reward"]) : 0,
        "closed": closed
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping buildDeliverySettlement(object user, string contractId,
    mapping context, int delivered)
{
    mapping ret = ([ "receipt": ([]), "failure": 0, "uncertain": 0,
        "rollback": 1, "restore reward": 0, "operation id": "" ]);
    mapping active = user->getActiveContracts();
    mapping updated = mappingp(active) ? active[contractId] : 0;
    if (!mappingp(updated))
    {
        ret["failure"] = 1;
    }
    else
    {
        mapping quote = deliveryReceiptValues(contractId, context, updated,
            delivered);
        int closed = quote["closed"];
        int reward = quote["reward"];
        ret["operation id"] = contractDeliveryOperationId(user, contractId,
            context["delivered"], delivered, context["signature"]);

        if (sizeof(ret["operation id"]) > 512 ||
            !function_exists("settleContractDelivery", user) ||
            !function_exists("queryContractDeliverySettlement", user))
        {
            ret["failure"] = 1;
        }
        else
        {
            if (closed && applyContractDeliveryReward(user, contractId,
                closed, reward))
            {
                ret["restore reward"] = 1;
            }
            else if (closed)
            {
                ret["failure"] = 1;
            }
            if (!ret["failure"])
            {
                mapping receipt = settleContractDeliveryReceipt(user,
                    ret["operation id"], contractId, quote);
                ret["receipt"] = receipt["receipt"];
                ret["failure"] = receipt["failed"];
                ret["uncertain"] = receipt["uncertain"];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int completeContractDelivery(object user, string contractId,
    mapping context, int delivered)
{
    int ret = -1;
    mapping outcome = buildDeliverySettlement(user, contractId, context,
        delivered);
    if (outcome["uncertain"])
    {
        markContractDeliveryUncertain(user, outcome["operation id"]);
        outcome["rollback"] = 0;
    }
    if (outcome["failure"] && outcome["rollback"])
    {
        if (!restoreContractDeliveryState(user, contractId, context,
            outcome["restore reward"]))
        {
            markContractDeliveryUncertain(user, outcome["operation id"]);
            outcome["rollback"] = 0;
        }
    }
    else if (!outcome["failure"] && mappingp(outcome["receipt"]))
    {
        ret = to_int(outcome["receipt"]["delivered quantity"]);
    }

    if (ret < 0)
    {
        tell_object(user, outcome["rollback"] ?
            "Contract delivery was not saved; cargo and progress were "
            "restored. You may retry.\n" :
            "Contract delivery outcome or rollback is uncertain. Reconnect "
            "before retrying or saving.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping getContractDeliveryContext(object user, string contractId,
    string destination)
{
    mapping ret = 0;
    mapping active = user->getActiveContracts();
    if (mappingp(active) && mappingp(active[contractId]))
    {
        mapping contract = active[contractId];
        if (stringp(contract["destination"]) &&
            lower_case(contract["destination"]) == lower_case(destination))
        {
            mapping sourceInfo = findContractDeliverySource(user, contractId,
                contract["source port"]);
            object source = sourceInfo["source"];
            object vehicle = user->getVehicleForTradeRun(contractId);
            if (objectp(source) && !sourceInfo["ambiguous"] &&
                objectp(vehicle) &&
                function_exists("getCargoQuantity", vehicle))
            {
                mapping cargo = captureContractCargo(vehicle,
                    contract["item type"]);
                object tradingService = this_object();
                ret = ([
                    "contract": contract + ([]),
                    "delivered": to_int(contract["delivered"]),
                    "cash": tradingService->getTradingCash(user),
                    "experience": user->getTradingExperience(),
                    "source": source,
                    "vehicle": vehicle,
                    "cargo": cargo["cargo"],
                    "signature": cargo["signature"]
                ]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int deliverContractAtDestination(object user,
    string contractId, string destination)
{
    int ret = 0;
    if (objectp(user) && stringp(contractId) && sizeof(contractId) &&
        stringp(destination) && sizeof(destination) &&
        function_exists("getActiveContracts", user))
    {
        mapping context = getContractDeliveryContext(user, contractId,
            destination);
        if (mappingp(context))
        {
            ret = context["source"]->deliverContract(user, contractId);
            if (ret > 0)
            {
                ret = completeContractDelivery(user, contractId, context,
                    ret);
            }
        }
    }
    return ret;
}
