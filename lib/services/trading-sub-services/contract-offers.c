//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
public mapping queryAvailableContracts(object user)
{
    mapping ret = ([]);
    foreach (object port in this_object()->getAvailablePorts())
    {
        if (objectp(port) &&
            function_exists("queryAvailableContracts", port))
        {
            mapping available = port->queryAvailableContracts(user);
            if (mappingp(available))
            {
                foreach (string id in m_indices(available))
                {
                    mapping contract = available[id] + ([]);
                    contract["source port"] = port->getPortName();
                    ret[id] = contract;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int acceptContract(object user, string portName, string contractId)
{
    int ret = 0;
    object port = this_object()->getPort(portName);
    if (objectp(user) && objectp(port) &&
        function_exists("acceptContract", port))
    {
        mapping available = port->queryAvailableContracts(user);
        if (mappingp(available) && member(available, contractId))
        {
            mapping contract = available[contractId] + ([]);
            contract["source port"] = port->getPortName();
            int portAccepted = port->acceptContract(user->RealName(),
                contractId);
            int userAccepted = user->acceptContract(contractId, contract);
            if (portAccepted && userAccepted)
            {
                ret = 1;
            }
            else
            {
                user->removeActiveContract(contractId);
                port->revokeContract(user->RealName(), contractId);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int declineContract(object user, string portName, string contractId)
{
    int ret = 0;
    object port = 0;
    if (objectp(user) && stringp(portName) && sizeof(portName) &&
        stringp(contractId) && sizeof(contractId) &&
        function_exists("RealName", user))
    {
        foreach (object candidate in this_object()->getAvailablePorts())
        {
            if (objectp(candidate) &&
                function_exists("getPortName", candidate) &&
                lower_case(candidate->getPortName()) == lower_case(portName))
            {
                port = candidate;
            }
        }
        if (objectp(port) &&
            function_exists("queryAvailableContracts", port) &&
            function_exists("declineContract", port))
        {
            mapping available = port->queryAvailableContracts(user);
            if (mappingp(available) && member(available, contractId))
            {
                ret = port->declineContract(user->RealName(), contractId);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int calculateContractProgress(object player, mapping contract)
{
    int ret = 0;
    if (objectp(player) && mappingp(contract))
    {
        int delivered = member(contract, "delivered") ?
            contract["delivered"] : 0;
        int needed = to_int(contract["quantity"]);
        ret = needed > 0 ? (delivered * 100) / needed : 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping generateDeadline(int minutesFromNow)
{
    object environment = getService("environment");
    int nowYear = environment->currentYear();
    int nowDay = environment->currentDay();
    int nowMinute = environment->currentTime();
    int totalMinutes =
        (nowYear * 365 + nowDay) * 1440 + nowMinute + minutesFromNow;
    int year = totalMinutes / (365 * 1440);
    int day = (totalMinutes % (365 * 1440)) / 1440;
    int minute = totalMinutes % 1440;
    return ([ "year": year, "day": day, "minute": minute ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getMinutesUntilDeadline(mapping deadline)
{
    int ret = 0;
    object environment = getService("environment");
    int nowYear = environment->currentYear();
    int nowDay = environment->currentDay();
    int nowMinute = environment->currentTime();
    if (mappingp(deadline) && member(deadline, "year") &&
        member(deadline, "day") && member(deadline, "minute"))
    {
        int now = (nowYear * 365 + nowDay) * 1440 + nowMinute;
        int limit = (deadline["year"] * 365 + deadline["day"]) * 1440 +
            deadline["minute"];
        ret = limit - now;
    }
    else
    {
        raise_error("tradingService.c: Invalid deadline format.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string formatTimeLeft(int minutes)
{
    string ret = "";
    if (minutes <= 0)
    {
        ret = "expired";
    }
    else
    {
        int days = minutes / 1440;
        int hours = (minutes % 1440) / 60;
        int mins = minutes % 60;
        if (days > 0)
            ret += sprintf("%d day%s", days, days == 1 ? "" : "s");
        if (hours > 0)
            ret += (ret != "" ? ", " : "") +
                sprintf("%d hour%s", hours, hours == 1 ? "" : "s");
        if (mins > 0 && days == 0)
            ret += (ret != "" ? ", " : "") +
                sprintf("%d minute%s", mins, mins == 1 ? "" : "s");
        if (ret == "")
            ret = "less than a minute";
    }
    return ret;
}
