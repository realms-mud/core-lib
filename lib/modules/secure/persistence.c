//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/core/thing.c"; 

private nosave object dataAccess;
private nosave string uncertainLocalMarketSettlement = 0;
private nosave string uncertainContractDelivery = 0;
private nosave int uncertainPlayerSaveOutcome = 0;
private nosave int lostPlayerSaveResponseForTesting = 0;
private nosave int playerSaveCallForTesting = 0;
private int runtimeDomainRevision = 0;
private string UserName = "";

/////////////////////////////////////////////////////////////////////////////
private nomask void requireCertainPlayerSaveState()
{
    if (uncertainPlayerSaveOutcome)
    {
        raise_error("A player save has an uncertain outcome. Reconnect "
            "before saving or retrying a trade, transfer, or project.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask object DataAccess()
{
    if (!dataAccess)
    {
        dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    }
    return dataAccess;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getPlayerResourceSiteClaimOwner(string siteIdentity)
{
    string ret = 0;
    if (stringp(siteIdentity) && sizeof(siteIdentity))
    {
        ret = DataAccess()->getResourceSiteClaimOwner(siteIdentity);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getPlayerInfo()
{
    mapping ret = ([
        "userName": UserName
    ]);

    string *services = ({ "materialAttributes", "attributes",
        "biological", "combat", "races", "guilds", "quests",
        "research", "skills", "traits", "factions",
        "settings", "wizard", "domains", "inventory",
        "relationships", "trader"
    });

    foreach(string service in services)
    {
        object serviceObject = getModule(service);
        if (serviceObject)
        {
            ret += call_other(serviceObject,
                sprintf("send%s", capitalize(service)));
        }
    }
    ret["runtime domain revision"] = runtimeDomainRevision;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int persistPlayerState(object *removedItems)
{
    int ret = 0;
    string caller = program_name(previous_object());
    if (member(({ "/lib/services/warehouseService.c",
        "/lib/services/domainService.c",
        "/lib/services/holdingFleetDispatchService.c" }), caller) > -1 &&
        pointerp(removedItems))
    {
        mapping playerData = getPlayerInfo();
        mapping inventory = mappingp(playerData["inventory"]) ?
            playerData["inventory"] : ([]);

        requireCertainPlayerSaveState();
        foreach (object item in removedItems)
        {
            if (objectp(item))
            {
                m_delete(inventory, object_name(item));
            }
        }

        if (sizeof(playerData))
        {
            mixed failure = catch(
                DataAccess()->savePlayerData(playerData); nolog);
            if (failure)
            {
                uncertainPlayerSaveOutcome = 1;
                raise_error(sprintf("Player state save "
                    "outcome is uncertain: %O\n", failure));
            }
            else
            {
                runtimeDomainRevision =
                    to_int(playerData["runtime domain revision"]);
                ret = 1;
                if (lostPlayerSaveResponseForTesting > 0)
                {
                    playerSaveCallForTesting++;
                    if (playerSaveCallForTesting ==
                        lostPlayerSaveResponseForTesting)
                    {
                        uncertainPlayerSaveOutcome = 1;
                        ret = 0;
                    }
                }
            }
        }
    }
    else
    {
        raise_error("Unauthorized player state save.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int persistTravelEncounterSnapshot()
{
    int ret = 0;

    if (uncertainPlayerSaveOutcome)
    {
        ret = -1;
    }
    else
    {
        mapping playerData = ([]);
        mixed snapshotFailure =
            catch(playerData = getPlayerInfo(); nolog);
        if (!snapshotFailure && sizeof(playerData))
        {
            mixed saveFailure = catch(ret =
                DataAccess()->savePlayerDataWithOutcome(playerData);
                nolog);
            if (saveFailure)
            {
                ret = -1;
            }
            if (ret == 1)
            {
                runtimeDomainRevision =
                    to_int(playerData["runtime domain revision"]);
                this_object()->notify("onSaveSucceeded");
                if (lostPlayerSaveResponseForTesting > 0)
                {
                    playerSaveCallForTesting++;
                    if (playerSaveCallForTesting ==
                        lostPlayerSaveResponseForTesting)
                    {
                        ret = -1;
                    }
                }
            }
            if (ret == -1)
            {
                uncertainPlayerSaveOutcome = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int persistTraderBankSnapshot()
{
    int ret = 0;
    if (canAccessDatabase(previous_object()))
    {
        if (uncertainPlayerSaveOutcome)
        {
            ret = -1;
        }
        else
        {
            mapping playerData = ([]);
            mixed snapshotFailure =
                catch(playerData = getPlayerInfo(); nolog);
            if (!snapshotFailure)
            {
                if (function_exists("getDomainHoldingsForService",
                    this_object()))
                {
                    getService("dueWork")->
                        reconcileDomainProductionForPlayer(
                            this_object(), 0);
                    playerData = getPlayerInfo();
                }

                mixed saveFailure = catch(ret =
                    DataAccess()->savePlayerDataWithOutcome(playerData);
                    nolog);
                if (saveFailure)
                {
                    ret = -1;
                }
                else if (ret == 1)
                {
                    runtimeDomainRevision =
                        to_int(playerData["runtime domain revision"]);
                    this_object()->notify("onSaveSucceeded");
                    if (lostPlayerSaveResponseForTesting > 0)
                    {
                        playerSaveCallForTesting++;
                        if (playerSaveCallForTesting ==
                            lostPlayerSaveResponseForTesting)
                        {
                            ret = -1;
                        }
                    }
                }
            }
            else
            {
                ret = 0;
            }
            if (ret == -1)
            {
                uncertainPlayerSaveOutcome = 1;
            }
        }
    }
    else
    {
        raise_error("Unauthorized bank transaction snapshot save.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int bankTransactionNeedsReconnect()
{
    int ret = 0;
    if (member(({ "/lib/services/tradingService.c",
        "/lib/services/trading-sub-services/trader-finance.c",
        "/lib/modules/domains/trading/selectors/"
            "bankTransactionSelector.c",
        "/lib/modules/domains/trading/selectors/bankSelector.c" }),
        program_name(previous_object())) > -1)
    {
        ret = uncertainPlayerSaveOutcome;
    }
    else
    {
        raise_error("Unauthorized bank transaction status query.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setLostPlayerSaveResponseForTesting(int callNumber)
{
    int ret = 0;
    object caller = previous_object();

    if (objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0 &&
        intp(callNumber) && callNumber > 0)
    {
        lostPlayerSaveResponseForTesting = callNumber;
        playerSaveCallForTesting = 0;
        ret = 1;
    }
    else
    {
        raise_error("Unauthorized player save test configuration.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int personalWarehouseTransferNeedsReconnect()
{
    int ret = 0;
    if (member(({ "/lib/services/warehouseService.c",
        "/lib/services/holdingFleetDispatchService.c",
        "/lib/modules/domains/trading/selectors/"
            "warehousePersonalTransferSelector.c" }),
        program_name(previous_object())) > -1)
    {
        ret = uncertainPlayerSaveOutcome;
    }
    else
    {
        raise_error("Unauthorized personal warehouse transfer status query."
            "\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int domainStorehouseTransferNeedsReconnect()
{
    int ret = 0;
    if (member(({ "/lib/services/domainService.c",
        "/lib/modules/domains/domainStorehouseSelector.c" }),
        program_name(previous_object())) > -1)
    {
        ret = uncertainPlayerSaveOutcome;
    }
    else
    {
        raise_error("Unauthorized domain storehouse transfer status query."
            "\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int domainProjectStartNeedsReconnect()
{
    int ret = 0;
    if (member(({ "/lib/services/domainService.c",
        "/lib/modules/domains/buildComponentSelector.c" }),
        program_name(previous_object())) > -1)
    {
        ret = uncertainPlayerSaveOutcome;
    }
    else
    {
        raise_error("Unauthorized domain project save status query.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void save()
{
    if (canAccessDatabase(previous_object()))
    {
        if (uncertainPlayerSaveOutcome)
        {
            requireCertainPlayerSaveState();
        }
        else if (stringp(uncertainLocalMarketSettlement) ||
            stringp(uncertainContractDelivery))
        {
            string uncertainOperation =
                stringp(uncertainLocalMarketSettlement) ?
                uncertainLocalMarketSettlement : uncertainContractDelivery;
            raise_error(sprintf("Player save is blocked while settlement "
                "%s has an unknown database outcome. Reconnect before saving "
                "again.\n", uncertainOperation));
        }
        else
        {
            if (function_exists("getDomainHoldingsForService",
                this_object()))
            {
                getService("dueWork")->reconcileDomainProductionForPlayer(
                    this_object(), 0);
            }
            mapping playerData = getPlayerInfo();
            if (sizeof(playerData))
            {
                DataAccess()->savePlayerData(playerData);
                runtimeDomainRevision =
                    to_int(playerData["runtime domain revision"]);
            }
            this_object()->notify("onSaveSucceeded");
        }
    }
    else
    {
        write("This is where a stern message about trying to circumvent "
            "security should probably go: " + program_name(previous_object()) + "\n");
        destruct(this_object());
    }
}

/////////////////////////////////////////////////////////////////////////////
public mapping queryLocalMarketSettlement(string quoteId)
{
    mapping ret = ([]);

    if (program_name(previous_object()) !=
        "/lib/services/tradingService.c")
    {
        raise_error("Unauthorized local market receipt query.\n");
    }
    else if (!stringp(quoteId) || !sizeof(quoteId))
    {
        raise_error("Invalid local market receipt query.\n");
    }
    else
    {
        mapping playerData = getPlayerInfo();
        if (member(playerData, "name") &&
            stringp(playerData["name"]) && sizeof(playerData["name"]))
        {
            ret = DataAccess()->queryLocalMarketSettlement(
                playerData["name"], quoteId);
        }
        else
        {
            raise_error("Cannot query a market receipt without a player.\n");
        }
        if (mappingp(ret) && member(ret, "settled") && ret["settled"] &&
            uncertainLocalMarketSettlement == quoteId)
        {
            uncertainLocalMarketSettlement = 0;
        }
        if (mappingp(ret) && member(ret, "runtime domain revision") &&
            ret["settled"])
        {
            runtimeDomainRevision =
                to_int(ret["runtime domain revision"]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping settleContractDelivery(string operationId,
    string contractId, int previousDelivered, int deliveredQuantity,
    int resultingDelivered, int reward, int closed)
{
    mapping ret = ([]);

    if (program_name(previous_object()) !=
        "/lib/services/tradingService.c")
    {
        raise_error("Unauthorized contract delivery settlement request.\n");
    }
    else if (!stringp(operationId) || !sizeof(operationId) ||
        !stringp(contractId) || !sizeof(contractId) ||
        previousDelivered < 0 || deliveredQuantity <= 0 ||
        resultingDelivered != previousDelivered + deliveredQuantity ||
        reward < 0 || member(({ 0, 1 }), closed) < 0)
    {
        raise_error("Invalid contract delivery settlement request.\n");
    }
    else if (uncertainPlayerSaveOutcome)
    {
        requireCertainPlayerSaveState();
    }
    else if (stringp(uncertainContractDelivery) ||
        stringp(uncertainLocalMarketSettlement))
    {
        raise_error("A prior settlement outcome is still uncertain.\n");
    }
    else
    {
        mapping playerData = getPlayerInfo();
        ret = DataAccess()->settleContractDelivery(playerData, operationId,
            contractId, previousDelivered, deliveredQuantity,
            resultingDelivered, reward, closed);
        if (mappingp(ret) && ret["settled"])
        {
            runtimeDomainRevision =
                to_int(ret["runtime domain revision"]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping queryContractDeliverySettlement(string operationId)
{
    mapping ret = ([]);

    if (program_name(previous_object()) !=
        "/lib/services/tradingService.c")
    {
        raise_error("Unauthorized contract delivery receipt query.\n");
    }
    else if (!stringp(operationId) || !sizeof(operationId))
    {
        raise_error("Invalid contract delivery receipt query.\n");
    }
    else
    {
        mapping playerData = getPlayerInfo();
        if (member(playerData, "name") &&
            stringp(playerData["name"]) && sizeof(playerData["name"]))
        {
            ret = DataAccess()->queryContractDeliverySettlement(
                playerData["name"], operationId);
        }
        else
        {
            raise_error("Cannot query a contract receipt without a "
                "player.\n");
        }
        if (mappingp(ret) && ret["settled"] &&
            uncertainContractDelivery == operationId)
        {
            uncertainContractDelivery = 0;
        }
        if (mappingp(ret) && ret["settled"] &&
            member(ret, "runtime domain revision"))
        {
            runtimeDomainRevision =
                to_int(ret["runtime domain revision"]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void markContractDeliveryUncertain(string operationId)
{
    if (program_name(previous_object()) ==
        "/lib/services/tradingService.c" &&
        stringp(operationId) && sizeof(operationId))
    {
        uncertainContractDelivery = operationId;
    }
}

/////////////////////////////////////////////////////////////////////////////
public mapping settleLocalMarketOrder(object port, string quoteId,
    string item, string action, int quantity, int total,
    int expectedRevision, int expectedStock, int expectedBudget, int target,
    int newStock, int newBudget)
{
    mapping ret = ([]);

    if (program_name(previous_object()) !=
        "/lib/services/tradingService.c")
    {
        raise_error("Unauthorized local market settlement request.\n");
    }
    else if (!objectp(port) || !function_exists("isPort", port) ||
        !port->isPort() || !stringp(quoteId) || !sizeof(quoteId) ||
        !stringp(item) || !sizeof(item) ||
        !stringp(action) || member(({ "buy", "sell" }), action) < 0 ||
        quantity <= 0 ||
        total <= 0 || expectedRevision < 0 || expectedStock < 0 ||
        expectedBudget < 0 || target <= 0 || newStock < 0 ||
        newBudget < 0)
    {
        raise_error("Invalid local market settlement request.\n");
    }
    else if (uncertainPlayerSaveOutcome)
    {
        requireCertainPlayerSaveState();
    }
    else if (stringp(uncertainLocalMarketSettlement))
    {
        raise_error("A prior local market outcome is still uncertain.\n");
    }
    else
    {
        mapping playerData = getPlayerInfo();
        ret = DataAccess()->settleLocalMarketOrder(playerData,
            port->getPortName(), item, quoteId, action, quantity, total,
            expectedRevision, expectedStock, expectedBudget, target,
            newStock, newBudget);
        if (ret["settled"])
        {
            runtimeDomainRevision =
                to_int(ret["runtime domain revision"]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void markLocalMarketSettlementUncertain(string quoteId)
{
    if (program_name(previous_object()) == "/lib/services/tradingService.c" &&
        stringp(quoteId) && sizeof(quoteId))
    {
        uncertainLocalMarketSettlement = quoteId;
    }
}

/////////////////////////////////////////////////////////////////////////////
static nomask mixed extractSaveData(string key, mapping playerData)
{
    mixed ret = 0;
    if (playerData && sizeof(playerData) && member(playerData, key))
    {
        ret = playerData[key];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
static nomask mapping extractSavedMapping(string key, mapping playerData)
{
    mapping ret = ([]);

    if (member(playerData, key) && sizeof(playerData[key]))
    {
        string *list = m_indices(playerData[key]);
        foreach(string item in list)
        {
            string *elements = m_indices(playerData[key][item]);
            if (sizeof(elements))
            {
                ret[item] = ([]);

                foreach(string element in elements)
                {
                    ret[item][element] =
                        extractSaveData(element, playerData[key][item]);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void setPlayerInfo(mapping playerData)
{
    string *services = ({ "materialAttributes", "attributes",
        "biological", "combat", "races", "guilds", "quests",
        "research", "skills", "traits", "factions",
        "settings", "wizard", "trader", "domains", "inventory",
        "experiences", "relationships"
    });

    UserName = extractSaveData("userName", playerData);
    runtimeDomainRevision = member(playerData, "runtime domain revision") ?
        to_int(playerData["runtime domain revision"]) : 0;

    foreach(string service in services)
    {
        object serviceObject = getModule(service);
        if (serviceObject)
        {
            call_other(serviceObject, 
                sprintf("load%s", capitalize(service)), 
                playerData, 
                this_object());
        }
    }

    object questModule = getModule("quests");
    if (objectp(questModule))
    {
        questModule->restoreActiveQuestEvents();
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validatePlayerData(mapping playerData)
{
    return (sizeof(playerData) > 1) &&
        (playerData["strength"] > 0) &&
        (playerData["race"] != "") &&
        (sizeof(playerData["skills"]) > 1) &&
        (sizeof(playerData["traits"]) > 1);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void restore(string name)
{
    if (canAccessDatabase(previous_object()))
    {
        mapping playerData = DataAccess()->getPlayerData(name);
        uncertainPlayerSaveOutcome = 0;

        if (name == "guest")
        {
            playerData["name"] = getGuestName(this_object());
            setPlayerInfo(playerData);
            this_object()->notifySynchronous("onRestoreSucceeded");
        }
        else if (sizeof(playerData) > 1)
        {
            setPlayerInfo(playerData);

            if (!validatePlayerData(playerData))
            {
                this_object()->notifySynchronous("onCreationIncomplete");
            }
            else
            {
                this_object()->notifySynchronous("onRestoreSucceeded");
            }
        }
        else
        {
            this_object()->Name(name);
            this_object()->notifySynchronous("onRestoreFailed");
        }
        addUser(this_object());
        if (interactive(this_object()) &&
            member(inherit_list(this_object()),
                "/lib/tests/support/services/mockPlayer.c") < 0)
        {
            object dueWork = getService("dueWork");
            if (objectp(dueWork))
            {
                dueWork->start();
            }
        }
    }
    else
    {
        write("This is where a stern message about trying to circumvent "
            "security should probably go: " + program_name(previous_object()) + "\n");
        destruct(this_object());
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask string playerType(string name)
{
    return DataAccess()->playerType(name);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void saveCombatStatistics(object player, object foe)
{
    string foeKey = program_name(foe) + "#" + foe->Name();
    string playerName = player->Name();

    DataAccess()->saveCombatStatistics(playerName, foeKey,
        foe->Name(), foe->effectiveLevel());

    if (function_exists("Race", foe) && foe->Race())
    {
        DataAccess()->saveCombatStatisticsForRace(playerName, foe->Race());
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void updateLoginTime()
{
    DataAccess()->updateLoginTime(this_object()->Name());
}

/////////////////////////////////////////////////////////////////////////////
public nomask int bestKillMeetsLevel(int level)
{
    return DataAccess()->bestKillMeetsLevel(this_object()->Name(), level);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int racialKillsMeetCount(string race, int timesKilled)
{
    return DataAccess()->racialKillsMeetCount(
        this_object()->Name(), race, timesKilled);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getNemesis()
{
    return DataAccess()->getNemesis(this_object()->Name()) + ([]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getBestKill()
{
    return DataAccess()->getBestKill(this_object()->Name()) + ([]);
}

/////////////////////////////////////////////////////////////////////////////
public varargs int opinionOfCharacter(object target, int modifier)
{
    string targetKey = sprintf("%s#%s", program_name(target),
        target->Name() ? target->Name() : "any");

    int ret = DataAccess()->getOpinionOfCharacter(this_object()->Name(),
        targetKey);

    if (modifier)
    {
        ret += modifier;
        DataAccess()->setOpinionOfCharacter(this_object()->Name(),
            targetKey, ret);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string characterState(object target, string newState)
{
    string targetKey = sprintf("%s#%s", program_name(target),
        target->Name() ? target->Name() : "any");

    if (newState)
    {
        DataAccess()->setCharacterState(this_object()->Name(),
            targetKey, newState);
    }

    return DataAccess()->getCharacterState(this_object()->Name(),
        targetKey);
}

/////////////////////////////////////////////////////////////////////////////
public int playerExists(string name)
{
    return DataAccess()->playerExists(name);
}

/////////////////////////////////////////////////////////////////////////////
public void savePlayerDomains(string player, mapping data)
{
    requireCertainPlayerSaveState();
    mapping snapshot = data + ([]);
    snapshot["runtime domain revision"] = runtimeDomainRevision;
    object traderModule = getModule("trader");
    if (objectp(traderModule) &&
        function_exists("sendTrader", traderModule))
    {
        mapping traderData = traderModule->sendTrader();
        if (mappingp(traderData) && mappingp(traderData["trader"]))
        {
            snapshot["trader"] = traderData["trader"];
        }
    }
    DataAccess()->savePlayerDomains(player, snapshot);
    if (member(snapshot, "runtime domain revision"))
    {
        runtimeDomainRevision =
            to_int(snapshot["runtime domain revision"]);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping persistDomainCampaignCompletion(string campaignId,
    int expectedCampaignRevision, mapping payload)
{
    mapping ret = 0;

    if (uncertainPlayerSaveOutcome)
    {
        requireCertainPlayerSaveState();
    }
    else if (stringp(campaignId) && sizeof(campaignId) &&
        expectedCampaignRevision >= 0 && mappingp(payload))
    {
        mapping playerData = getPlayerInfo();
        ret = DataAccess()->completeSharedCampaignAndSaveRuntimeDomainSnapshot(
            this_object()->RealName(), playerData, campaignId,
            expectedCampaignRevision, payload);
        if (mappingp(ret) && member(ret, "runtime domain revision"))
        {
            runtimeDomainRevision =
                to_int(ret["runtime domain revision"]);
        }
        else
        {
            ret = 0;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping persistDomainCampaignRoundProgression(
    string campaignId, int expectedCampaignRevision, mapping payload)
{
    mapping ret = 0;

    if (uncertainPlayerSaveOutcome)
    {
        requireCertainPlayerSaveState();
    }
    else if (stringp(campaignId) && sizeof(campaignId) &&
        expectedCampaignRevision >= 0 && mappingp(payload) &&
        payload["phase"] == "orders")
    {
        mapping playerData = getPlayerInfo();
        ret = DataAccess()->
            advanceSharedCampaignAndSaveRuntimeDomainSnapshot(
                this_object()->RealName(), playerData, campaignId,
                expectedCampaignRevision, payload);
        if (mappingp(ret) && member(ret, "runtime domain revision"))
        {
            runtimeDomainRevision =
                to_int(ret["runtime domain revision"]);
        }
        else
        {
            ret = 0;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected int commitPlayerResourceSiteClaim(string player,
    string siteIdentity, string resourceId, string holding, mapping snapshot)
{
    return DataAccess()->claimResourceSiteAndSaveRuntimeDomainSnapshot(
        player, siteIdentity, resourceId, holding, snapshot);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int claimPlayerResourceSite(string player, string siteIdentity,
    string resourceId, string holding, mapping data)
{
    int ret = 0;
    mapping snapshot = mappingp(data) ? data + ([]) : ([]);
    snapshot["runtime domain revision"] = runtimeDomainRevision;
    object traderModule = getModule("trader");

    if (uncertainPlayerSaveOutcome)
    {
        requireCertainPlayerSaveState();
    }
    else if (objectp(traderModule) &&
        function_exists("sendTrader", traderModule))
    {
        mapping traderData = traderModule->sendTrader();
        if (mappingp(traderData) && mappingp(traderData["trader"]))
        {
            snapshot["trader"] = traderData["trader"];
        }
    }

    ret = commitPlayerResourceSiteClaim(player, siteIdentity, resourceId,
        holding, snapshot);
    if (ret && member(snapshot, "runtime domain revision"))
    {
        runtimeDomainRevision = to_int(snapshot["runtime domain revision"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getPlayerDomains(string player)
{
    return DataAccess()->getPlayerDomains(player);
}

/////////////////////////////////////////////////////////////////////////////
public nomask string UserName()
{
    return UserName;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setUserName(string name)
{
    if (sizeof(regexp(({ object_name(previous_object()) }), 
        "/secure/login")))
    {
        UserName = name;
    }
}
