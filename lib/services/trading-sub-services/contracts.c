//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private object findContractPort(string portName)
{
    object result = 0;
    object tradingService = this_object();
    if (stringp(portName) && sizeof(portName))
    {
        foreach (object port in tradingService->getAvailablePorts())
        {
            if (objectp(port) && function_exists("getPortName", port) &&
                lower_case(port->getPortName()) == lower_case(portName))
            {
                result = port;
            }
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int revokeAbandonedContract(object user, object sourcePort,
    string contractId, mapping contract)
{
    int result = 0;
    if (objectp(sourcePort) &&
        function_exists("revokeContract", sourcePort) &&
        user->removeActiveContract(contractId))
    {
        if (sourcePort->revokeContract(user->RealName(), contractId))
        {
            user->unassignVehicleFromTradeRun(contractId);
            result = 1;
        }
        else
        {
            user->acceptContract(contractId, contract);
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int abandonContract(object user, string contractId)
{
    int result = 0;
    if (objectp(user) && stringp(contractId) && sizeof(contractId) &&
        function_exists("RealName", user) &&
        function_exists("getActiveContracts", user) &&
        function_exists("removeActiveContract", user) &&
        function_exists("getVehicleForTradeRun", user) &&
        function_exists("unassignVehicleFromTradeRun", user))
    {
        mapping active = user->getActiveContracts();
        if (mappingp(active) && mappingp(active[contractId]) &&
            to_int(active[contractId]["delivered"]) == 0 &&
            stringp(active[contractId]["source port"]))
        {
            object sourcePort = findContractPort(
                active[contractId]["source port"]);
            result = revokeAbandonedContract(user, sourcePort, contractId,
                active[contractId]);
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int restoreContractSource(object user, object sourcePort,
    string contractId, mapping contract, object vehicle)
{
    int restored = 0;
    int wasAccepted = sourcePort->hasAcceptedContract(user->RealName(),
        contractId);
    int sourceRestored = wasAccepted ||
        sourcePort->acceptContract(user->RealName(), contractId);
    if (sourceRestored && user->acceptContract(contractId, contract))
    {
        restored = !objectp(vehicle) ||
            user->assignVehicleToTradeRun(contractId, vehicle);
        if (!restored)
        {
            user->removeActiveContract(contractId);
        }
    }
    if (!restored && sourceRestored && !wasAccepted)
    {
        sourcePort->revokeContract(user->RealName(), contractId);
    }
    return restored;
}

/////////////////////////////////////////////////////////////////////////////
public int restoreAbandonedContract(object user, string contractId,
    mapping contract, object vehicle)
{
    int result = 0;
    object sourcePort = objectp(user) && mappingp(contract) &&
        stringp(contract["source port"]) ?
        findContractPort(contract["source port"]) : 0;
    if (objectp(sourcePort) && objectp(user) &&
        stringp(contractId) && sizeof(contractId) &&
        function_exists("RealName", user) &&
        function_exists("getActiveContracts", user) &&
        function_exists("assignVehicleToTradeRun", user) &&
        mappingp(user->getActiveContracts()) &&
        !member(user->getActiveContracts(), contractId) &&
        function_exists("acceptContract", sourcePort) &&
        function_exists("hasAcceptedContract", sourcePort) &&
        function_exists("revokeContract", sourcePort))
    {
        result = restoreContractSource(user, sourcePort, contractId,
            contract, vehicle);
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
