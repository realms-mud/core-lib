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
        mapping warehouse = user->getWarehouse(location);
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
private nomask int bankTransactionReceiptStatus(object user,
    string requestId, string transactionType, int amount)
{
    int ret = 0;
    if (objectp(user) && function_exists("getBankTransactionReceipt", user))
    {
        mapping receipt = user->getBankTransactionReceipt(requestId);
        if (mappingp(receipt) && sizeof(receipt))
        {
            ret = receipt["type"] == transactionType &&
                receipt["amount"] == amount ? 1 : -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canExecuteBankTransaction(object user,
    string transactionType, int amount)
{
    int ret = 0;
    mapping state = this_object()->getFinancialState(user);
    if (mappingp(state) && amount > 0)
    {
        switch (transactionType)
        {
            case "deposit":
                ret = amount <= state["cash"];
                break;
            case "withdraw":
                ret = amount <= state["bank"];
                break;
            case "borrow":
                ret = amount <= this_object()->getMaximumLoan(user);
                break;
            case "repay":
                ret = amount <= state["cash"] &&
                    amount <= state["debt"];
                break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyBankTransaction(object user,
    string transactionType, int amount)
{
    int ret = 0;
    switch (transactionType)
    {
        case "deposit":
            ret = this_object()->depositMoney(user, amount);
            break;
        case "withdraw":
            ret = this_object()->withdrawMoney(user, amount);
            break;
        case "borrow":
            ret = this_object()->borrowMoney(user, amount);
            break;
        case "repay":
            ret = this_object()->repayDebt(user, amount);
            break;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistBankTransactionState(object user)
{
    int ret = 0;
    if (objectp(user) && function_exists("persistBankTransactionState", user))
    {
        ret = user->persistBankTransactionState();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int bankTransactionNeedsReconnect(object user)
{
    int ret = 0;
    if (objectp(user) && function_exists("bankTransactionNeedsReconnect",
        user))
    {
        ret = user->bankTransactionNeedsReconnect();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping bankTransactionIntent(string requestId,
    string transactionType, int amount)
{
    return ([
        "request id": requestId,
        "type": transactionType,
        "amount": amount
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int setBankTransactionIntent(object user, string requestId,
    string transactionType, int amount)
{
    int ret = 0;
    if (objectp(user) && function_exists("setPendingBankTransaction", user))
    {
        ret = user->setPendingBankTransaction(bankTransactionIntent(
            requestId, transactionType, amount));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int clearBankTransactionIntent(object user, string requestId)
{
    int ret = 0;
    if (objectp(user) && function_exists("clearPendingBankTransaction", user))
    {
        ret = user->clearPendingBankTransaction(requestId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreBankTransactionIntent(object user,
    string requestId, string transactionType, int amount)
{
    if (objectp(user) && function_exists("setPendingBankTransaction", user))
    {
        user->setPendingBankTransaction(bankTransactionIntent(requestId,
            transactionType, amount));
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int removeBankTransactionReceipt(object user,
    string requestId)
{
    int ret = 0;
    if (objectp(user) && function_exists("removeBankTransactionReceipt",
        user))
    {
        ret = user->removeBankTransactionReceipt(requestId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recordBankTransactionReceipt(object user,
    string requestId, string transactionType, int amount)
{
    int ret = 0;
    if (objectp(user) && function_exists("recordBankTransactionReceipt",
        user))
    {
        ret = user->recordBankTransactionReceipt(requestId, ([
            "type": transactionType,
            "amount": amount
        ]));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int executeBankTransaction(object user,
    string transactionType, int amount, string requestId)
{
    int ret = 0;
    string useRequestId = requestId;
    if (!stringp(useRequestId) || !sizeof(useRequestId))
    {
        useRequestId = sprintf("bank-%d-%d", time(),
            random(1000000000));
    }

    if (objectp(user) && sizeof(useRequestId) <= 128 &&
        !bankTransactionNeedsReconnect(user))
    {
        int receiptStatus = bankTransactionReceiptStatus(user,
            useRequestId, transactionType, amount);
        if (receiptStatus == 1)
        {
            ret = 4;
        }
        else if (!receiptStatus)
        {
            mapping pending = user->getPendingBankTransaction();
            int hasPending = mappingp(pending) && sizeof(pending);
            if (!hasPending || (pending["request id"] == useRequestId &&
                pending["type"] == transactionType &&
                pending["amount"] == amount))
            {
                mapping original = this_object()->getFinancialState(user);
                this_object()->calculateInterest(user);
                mapping previous = this_object()->getFinancialState(user);
                if (mappingp(original) &&
                    canExecuteBankTransaction(user, transactionType,
                        amount))
                {
                    if (hasPending || setBankTransactionIntent(user,
                        useRequestId, transactionType, amount))
                    {
                        int intentSave = hasPending ? 1 :
                            persistBankTransactionState(user);
                        if (intentSave == 1)
                        {
                            int success = applyBankTransaction(user,
                                transactionType, amount);
                            if (success &&
                                recordBankTransactionReceipt(user,
                                    useRequestId, transactionType, amount) &&
                                clearBankTransactionIntent(user, useRequestId))
                            {
                                int saveResult =
                                    persistBankTransactionState(user);
                                if (saveResult == 1)
                                {
                                    ret = 1;
                                }
                                else
                                {
                                    this_object()->setFinancialState(user,
                                        previous);
                                    removeBankTransactionReceipt(user,
                                        useRequestId);
                                    restoreBankTransactionIntent(user,
                                        useRequestId, transactionType, amount);
                                    ret = saveResult == -1 ? 3 : 2;
                                }
                            }
                            else
                            {
                                this_object()->setFinancialState(user,
                                    previous);
                                removeBankTransactionReceipt(user,
                                    useRequestId);
                                restoreBankTransactionIntent(user,
                                    useRequestId, transactionType, amount);
                                ret = 2;
                            }
                        }
                        else
                        {
                            this_object()->setFinancialState(user, original);
                            if (intentSave == 0 && !hasPending)
                            {
                                clearBankTransactionIntent(user, useRequestId);
                            }
                            ret = intentSave == -1 ? 3 : 2;
                        }
                    }
                }
                else
                {
                    this_object()->setFinancialState(user, original);
                }
            }
        }
    }
    else if (objectp(user) && bankTransactionNeedsReconnect(user))
    {
        ret = 3;
    }

    return ret;
}
