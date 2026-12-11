//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getFinancialState(object user)
{
    mapping ret = ([]);
    if (objectp(user) && function_exists("getTradingFinancialState", user))
    {
        ret = user->getTradingFinancialState();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setFinancialState(object user, mapping state)
{
    int ret = objectp(user) &&
        function_exists("setTradingFinancialState", user) &&
        user->setTradingFinancialState(state);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void calculateInterest(object user)
{
    mapping state = this_object()->getFinancialState(user);
    object environment = getService("environment");
    int currentDay = objectp(environment) ? environment->currentDay() : 0;
    int currentYear = objectp(environment) ? environment->currentYear() : 0;
    int interestDay = state["last interest calculation"];
    int interestYear = state["last interest calculation year"];
    int daysPassed = ((currentYear - interestYear) * 365) +
        currentDay - interestDay;

    if (mappingp(state) && objectp(user) &&
        function_exists("hasTradingFinancialState", user) &&
        user->hasTradingFinancialState())
    {
        if (daysPassed < 0)
        {
            state["last interest calculation"] = currentDay;
            state["last interest calculation year"] = currentYear;
        }
        else if (daysPassed >= 30)
        {
            int monthsPassed = daysPassed / 30;
            for (int index = 0; index < monthsPassed; index++)
            {
                state["debt"] = to_int(state["debt"] * 11 / 10);
                state["bank"] = to_int(state["bank"] * 1005 / 1000);
            }
            interestDay = currentDay - (daysPassed % 30);
            interestYear = currentYear;
            if (interestDay < 0)
            {
                interestDay += 365;
                interestYear--;
            }
            state["last interest calculation"] = interestDay;
            state["last interest calculation year"] = interestYear;
        }
        this_object()->setFinancialState(user, state);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getTradingCash(object user)
{
    this_object()->calculateInterest(user);
    mapping state = this_object()->getFinancialState(user);
    return state["cash"];
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getTradingBank(object user)
{
    this_object()->calculateInterest(user);
    mapping state = this_object()->getFinancialState(user);
    return state["bank"];
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getTradingDebt(object user)
{
    this_object()->calculateInterest(user);
    mapping state = this_object()->getFinancialState(user);
    return state["debt"];
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getTradingDateString()
{
    string ret = "";
    object environment = getService("environment");
    if (objectp(environment))
    {
        ret = sprintf("%s, %d", environment->currentMonth(),
            environment->currentYear());
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTradingData(object user)
{
    mapping ret = ([]);
    if (objectp(user))
    {
        this_object()->calculateInterest(user);
        mapping state = this_object()->getFinancialState(user);
        string location = user->getCurrentLocation();
        mapping warehouse = user->getWarehouseState(location);
        if (!sizeof(warehouse))
        {
            warehouse = ([
                "capacity": 10000,
                "inventory": ([]),
                "rent paid": time() + 2592000
            ]);
        }
        ret = ([
            "firm": user->getFirmName(),
            "starting choice": user->getStartingChoice(),
            "cash": state["cash"],
            "bank": state["bank"],
            "debt": state["debt"],
            "location": location,
            "date": this_object()->getTradingDateString(),
            "vehicles": map(user->getVehicles(),
                (: $1->getBlueprint() :)),
            "warehouse": warehouse
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getTradingNetWorth(object user)
{
    int ret = 0;
    if (objectp(user))
    {
        this_object()->calculateInterest(user);
        mapping state = this_object()->getFinancialState(user);
        int vehicleValue = 0;
        foreach (object vehicle in user->getVehicles())
        {
            if (objectp(vehicle))
            {
                mapping blueprint = vehicle->getBlueprint();
                if (mappingp(blueprint) && member(blueprint, "cost"))
                {
                    vehicleValue += blueprint["cost"];
                }
            }
        }
        ret = state["cash"] + state["bank"] + vehicleValue - state["debt"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isTradingBankrupt(object user)
{
    int ret = 0;
    if (objectp(user))
    {
        this_object()->calculateInterest(user);
        mapping state = this_object()->getFinancialState(user);
        ret = state["cash"] <= 0 && state["bank"] <= 0 &&
            state["debt"] > 0 && !sizeof(user->getVehicles());
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canRetireFromTrading(object user)
{
    return this_object()->getTradingNetWorth(user) >= 100000;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getTradingRetirementRating(object user)
{
    int netWorth = this_object()->getTradingNetWorth(user);
    string ret = "Struggling Peddler";
    if (netWorth >= 1000000)
    {
        ret = "Trade Emperor";
    }
    else if (netWorth >= 500000)
    {
        ret = "Master Merchant";
    }
    else if (netWorth >= 250000)
    {
        ret = "Wealthy Trader";
    }
    else if (netWorth >= 100000)
    {
        ret = "Successful Merchant";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void addTradingExperience(object user, int amount)
{
    if (objectp(user) && intp(amount))
    {
        int experience = user->getTradingExperience() + amount;
        if (experience >= 100)
        {
            tell_object(user,
                "Your trading experience has increased significantly!");
            experience -= 100;
        }
        user->setTradingExperience(experience);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void modifyTradingReputation(object user, string faction,
    int amount, string reason)
{
    object factionService = objectp(user) ? user->getModule("factions") : 0;
    if (objectp(factionService))
    {
        factionService->updateFactionDisposition(faction, amount);
        if (amount > 0)
        {
            tell_object(user, sprintf(
                "Your reputation with %s improves (%s).", faction, reason));
        }
        else if (amount < 0)
        {
            tell_object(user, sprintf(
                "Your reputation with %s declines (%s).", faction, reason));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTradingReputations(object user)
{
    mapping ret = ([]);
    object factions = getService("factions");
    object factionService = objectp(user) ? user->getModule("factions") : 0;
    if (objectp(factions) && objectp(factionService))
    {
        foreach (string factionPath in factions->getTradingFactions())
        {
            if (file_size(factionPath) > 0)
            {
                ret[factionPath] =
                    factionService->factionReputationToward(factionPath);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int depositMoney(object user, int amount)
{
    int ret = 0;
    mapping state = this_object()->getFinancialState(user);
    if (mappingp(state) && amount > 0 && amount <= state["cash"])
    {
        state["cash"] -= amount;
        state["bank"] += amount;
        ret = this_object()->setFinancialState(user, state);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int withdrawMoney(object user, int amount)
{
    int ret = 0;
    mapping state = this_object()->getFinancialState(user);
    if (mappingp(state) && amount > 0 && amount <= state["bank"])
    {
        state["bank"] -= amount;
        state["cash"] += amount;
        ret = this_object()->setFinancialState(user, state);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getMaximumLoan(object user)
{
    int ret = 0;
    if (objectp(user))
    {
        this_object()->calculateInterest(user);
        mapping state = this_object()->getFinancialState(user);
        int debt = state["debt"];
        ret = (state["cash"] + state["bank"] - debt) * 2;
        if (ret < 1000) ret = 1000;
        else if (ret > 1000000) ret = 1000000;
        ret -= debt;
        if (ret < 0) ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int borrowMoney(object user, int amount)
{
    int ret = 0;
    int maxLoan = objectp(user) ? this_object()->getMaximumLoan(user) : 0;
    mapping state = this_object()->getFinancialState(user);
    if (mappingp(state) && amount > 0 && amount <= maxLoan)
    {
        state["cash"] += amount;
        state["debt"] += amount;
        ret = this_object()->setFinancialState(user, state);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int repayDebt(object user, int amount)
{
    int ret = 0;
    mapping state = this_object()->getFinancialState(user);
    if (mappingp(state) && amount > 0 && amount <= state["cash"] &&
        amount <= state["debt"])
    {
        state["cash"] -= amount;
        state["debt"] -= amount;
        ret = this_object()->setFinancialState(user, state);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int executeBankTransaction(object user, string transactionType,
    int amount)
{
    int ret = 0;
    int success = 0;
    mapping previous = this_object()->getFinancialState(user);
    if (mappingp(previous) &&
        member(({ "deposit", "withdraw", "borrow", "repay" }),
            transactionType) >= 0 && amount > 0)
    {
        this_object()->calculateInterest(user);
        if (transactionType == "deposit")
            success = this_object()->depositMoney(user, amount);
        else if (transactionType == "withdraw")
            success = this_object()->withdrawMoney(user, amount);
        else if (transactionType == "borrow")
            success = this_object()->borrowMoney(user, amount);
        else
            success = this_object()->repayDebt(user, amount);
        if (success)
        {
            ret = user->persistTradingState() ? 1 : 2;
        }
        if (ret != 1)
        {
            this_object()->setFinancialState(user, previous);
        }
    }
    return ret;
}
