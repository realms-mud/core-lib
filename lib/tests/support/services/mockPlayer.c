//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/realizations/player.c";
virtual inherit "/lib/tests/support/services/mock-observations.c";

private string lastCatch = 0;
private string *catchList = ({ });
private string *gmcpFrames = ({ });
private int failWarehouseCargoInsertion = 0;
private mapping localMarketReceipts = ([]);
private int failLocalMarketSettlement = 0;
private int loseLocalMarketSettlementResponse = 0;
private mapping contractDeliveryReceipts = ([]);
private int failContractDeliverySettlement = 0;
private int loseContractDeliverySettlementResponse = 0;
private int failDomainSnapshotSave = 0;
private int failTradingStatePersistence = 0;
private int failTradingStatePersistenceOnCall = 0;
private int bankTransactionPersistenceCall = 0;
private int forceTradingStatePersistenceSuccess = 0;
private int failPersonalWarehouseTransferPersistence = 0;
private int failPersonalWarehouseTransferPersistenceOnCall = 0;
private int playerStatePersistenceCall = 0;
private int failDomainProjectPersistence = 0;
private int uncertainPlayerSaveOutcome = 0;
private int uncertainTravelEncounterPersistence = 0;
private int loseTravelEncounterSaveResponse = 0;
private mapping travelEncounterSnapshot = ([]);
private int skipDomainSnapshotSave = 0;
private string domainSnapshotSaveFailure = "";
private object *OnlineDomainOwnersForTest = ({});

/////////////////////////////////////////////////////////////////////////////
protected object findOnlineDomainOwner(string ownerName)
{
    object ret = 0;
    foreach (object owner in OnlineDomainOwnersForTest)
    {
        if (objectp(owner) && owner->RealName() == ownerName)
        {
            ret = owner;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void setOnlineDomainOwnerForTest(object owner)
{
    OnlineDomainOwnersForTest = objectp(owner) ? ({ owner }) : ({});
}

/////////////////////////////////////////////////////////////////////////////
public void addOnlineDomainOwnerForTest(object owner)
{
    if (objectp(owner) &&
        member(OnlineDomainOwnersForTest, owner) < 0)
    {
        OnlineDomainOwnersForTest += ({ owner });
    }
}

/////////////////////////////////////////////////////////////////////////////
protected int experienceOwnerId()
{
    return 1;
}

/////////////////////////////////////////////////////////////////////////////
protected object experiencesService()
{
    return this_object();
}

/////////////////////////////////////////////////////////////////////////////
public void agePlayer(int amount)
{
    this_object().materialAttributesHeartBeat(amount);
}

/////////////////////////////////////////////////////////////////////////////
public void catch_tell(string message)
{
    lastCatch = message;
    catchList += ({ message });
}

/////////////////////////////////////////////////////////////////////////////
public string caughtMessage()
{
    return lastCatch;
}

/////////////////////////////////////////////////////////////////////////////
public string *caughtMessages()
{
    return catchList + ({ });
}

/////////////////////////////////////////////////////////////////////////////
public void resetCatchList()
{
    catchList = ({ });
    lastCatch = 0;
}

/////////////////////////////////////////////////////////////////////////////
public int playerExists(string name)
{
    return 1;
}

/////////////////////////////////////////////////////////////////////////////
// Test seam: capture the raw bytes the GMCP module would write to the socket
// instead of calling binary_message() (which requires a real interactive
// connection). Store the decoded string so tests can assert on package/body.
/////////////////////////////////////////////////////////////////////////////
protected int writeBytesToConnection(int *data)
{
    if (pointerp(data) && sizeof(data))
    {
        gmcpFrames += ({ to_string(data) });
    }
    return sizeof(data);
}

/////////////////////////////////////////////////////////////////////////////
// Test helper: enable GMCP on the mock without triggering the full telnet
// negotiation lifecycle (subscriber clone + initial pushes). Tests that need
// the subscriber must set it up themselves via gmcpEventSubscriber directly.
/////////////////////////////////////////////////////////////////////////////
public void enableGmcp()
{
    setGmcpEnabled(1);
}

/////////////////////////////////////////////////////////////////////////////
public int seedDomainUpgradeForTest(string location, string element,
    string upgrade)
{
    return seedDomainUpgradeForTesting(location, element, upgrade);
}

/////////////////////////////////////////////////////////////////////////////
public int setDomainFacilityProductionTimeForTest(string location,
    int timestamp)
{
    return setDomainFacilityProductionTimeForTesting(location, timestamp);
}

/////////////////////////////////////////////////////////////////////////////
public int setDomainFacilityStockForTest(string location, int quantity)
{
    return setDomainFacilityStockForTesting(location, quantity);
}

/////////////////////////////////////////////////////////////////////////////
public int seedDomainResourceSiteWorkOrderForTest(string location,
    string siteIdentity, mapping workOrder)
{
    return seedDomainResourceSiteWorkOrderForTesting(location, siteIdentity,
        workOrder);
}

/////////////////////////////////////////////////////////////////////////////
public int setDomainResourceSiteProductionTimeForTest(string location,
    string siteIdentity, int timestamp)
{
    return setDomainResourceSiteProductionTimeForTesting(location,
        siteIdentity, timestamp);
}

/////////////////////////////////////////////////////////////////////////////
public void failDomainSnapshotSaveForTest(int value)
{
    failDomainSnapshotSave = value;
}

/////////////////////////////////////////////////////////////////////////////
public void failTradingStatePersistenceForTest(int value)
{
    failTradingStatePersistence = value;
}

/////////////////////////////////////////////////////////////////////////////
public void failTradingStatePersistenceOnCallForTest(int callNumber)
{
    failTradingStatePersistenceOnCall = callNumber;
    bankTransactionPersistenceCall = 0;
}

/////////////////////////////////////////////////////////////////////////////
public void succeedTradingStatePersistenceForTest(int value)
{
    forceTradingStatePersistenceSuccess = value;
}

/////////////////////////////////////////////////////////////////////////////
public void failPersonalWarehouseTransferPersistenceForTest(int value)
{
    failPersonalWarehouseTransferPersistence = value;
}

/////////////////////////////////////////////////////////////////////////////
public void failPersonalWarehouseTransferPersistenceOnCallForTest(
    int callNumber)
{
    failPersonalWarehouseTransferPersistenceOnCall = callNumber;
    playerStatePersistenceCall = 0;
}

/////////////////////////////////////////////////////////////////////////////
public int persistPlayerState(object *removedItems)
{
    int ret = pointerp(removedItems) &&
        !failPersonalWarehouseTransferPersistence &&
        !failDomainProjectPersistence;
    if (failPersonalWarehouseTransferPersistenceOnCall > 0)
    {
        playerStatePersistenceCall++;
        ret &&= playerStatePersistenceCall !=
            failPersonalWarehouseTransferPersistenceOnCall;
    }
    if (!ret)
    {
        uncertainPlayerSaveOutcome = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int persistTravelEncounterState()
{
    int ret = 1;

    if (uncertainTravelEncounterPersistence)
    {
        ret = -1;
    }
    else if (failTradingStatePersistence)
    {
        ret = 0;
    }
    else
    {
        travelEncounterSnapshot = ([
            "trader": sendTrader(),
            "factions": sendFactions()
        ]);
        if (loseTravelEncounterSaveResponse)
        {
            uncertainTravelEncounterPersistence = 1;
            loseTravelEncounterSaveResponse = 0;
            ret = -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void loseTravelEncounterSaveResponseForTest(int value)
{
    loseTravelEncounterSaveResponse = value;
}

/////////////////////////////////////////////////////////////////////////////
public mapping travelEncounterSnapshotForTest()
{
    return travelEncounterSnapshot + ([]);
}

/////////////////////////////////////////////////////////////////////////////
public int personalWarehouseTransferNeedsReconnect()
{
    return uncertainPlayerSaveOutcome;
}

/////////////////////////////////////////////////////////////////////////////
public int domainStorehouseTransferNeedsReconnect()
{
    return uncertainPlayerSaveOutcome;
}

/////////////////////////////////////////////////////////////////////////////
public int domainProjectStartNeedsReconnect()
{
    return uncertainPlayerSaveOutcome;
}

/////////////////////////////////////////////////////////////////////////////
public void failDomainProjectPersistenceForTest(int value)
{
    failDomainProjectPersistence = value;
}

/////////////////////////////////////////////////////////////////////////////
public void resetPlayerSaveOutcomeForTest()
{
    failPersonalWarehouseTransferPersistence = 0;
    failDomainProjectPersistence = 0;
    failPersonalWarehouseTransferPersistenceOnCall = 0;
    failTradingStatePersistence = 0;
    failTradingStatePersistenceOnCall = 0;
    bankTransactionPersistenceCall = 0;
    playerStatePersistenceCall = 0;
    forceTradingStatePersistenceSuccess = 0;
    uncertainPlayerSaveOutcome = 0;
    uncertainTravelEncounterPersistence = 0;
    loseTravelEncounterSaveResponse = 0;
    travelEncounterSnapshot = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected int saveTraderStateForPersistence()
{
    int result = failTradingStatePersistence ? 0 :
        (forceTradingStatePersistenceSuccess ? 1 :
            ::saveTraderStateForPersistence());
    return result;
}

/////////////////////////////////////////////////////////////////////////////
protected int persistBankTransactionSnapshot()
{
    int ret = 1;
    bankTransactionPersistenceCall++;
    if (failTradingStatePersistence ||
        (failTradingStatePersistenceOnCall > 0 &&
            bankTransactionPersistenceCall ==
                failTradingStatePersistenceOnCall))
    {
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int bankTransactionNeedsReconnect()
{
    return uncertainPlayerSaveOutcome;
}

/////////////////////////////////////////////////////////////////////////////
public void skipDomainSnapshotSaveForTest(int value)
{
    skipDomainSnapshotSave = value;
}

/////////////////////////////////////////////////////////////////////////////
public string domainSnapshotSaveFailureForTest()
{
    return domainSnapshotSaveFailure;
}

/////////////////////////////////////////////////////////////////////////////
public void savePlayerDomains(string player, mapping data)
{
    domainSnapshotSaveFailure = "";
    if (failDomainSnapshotSave)
    {
        raise_error("Test failure saving runtime domain snapshot.\n");
    }
    else if (!skipDomainSnapshotSave)
    {
        mixed saveError = catch(::savePlayerDomains(player, data); nolog);
        if (saveError)
        {
            domainSnapshotSaveFailure = sprintf("%O", saveError);
            raise_error(domainSnapshotSaveFailure);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public mapping snapshotQuestsForTest()
{
    return sendQuests();
}

/////////////////////////////////////////////////////////////////////////////
public int seedDomainCampaignProviderForTest(string location, string section,
    string blueprint)
{
    return seedDomainCampaignProviderForTesting(location, section,
        blueprint);
}

/////////////////////////////////////////////////////////////////////////////
public int resetNpcEnclaveForTest()
{
    return resetNpcEnclaveForTesting();
}

/////////////////////////////////////////////////////////////////////////////
public int seedDomainUnitForTest(string location, string unitId,
    string troopType, mapping provider, int strength)
{
    return seedDomainUnitForTesting(location, unitId, troopType, provider,
        strength);
}

/////////////////////////////////////////////////////////////////////////////
public mapping snapshotDomainsForTest()
{
    return sendDomains();
}

/////////////////////////////////////////////////////////////////////////////
public mapping snapshotMaterialAttributesForTest()
{
    return sendMaterialAttributes();
}

/////////////////////////////////////////////////////////////////////////////
public mapping getPlayerDataForTest(string name)
{
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    mapping ret = dataAccess->getPlayerData(name);
    destruct(dataAccess);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void savePlayerDataForTest(mapping data)
{
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    dataAccess->savePlayerData(data);
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
public object restorePlayerForTest(string name)
{
    object ret = clone_object("/lib/realizations/player.c");
    ret->restore(name);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public void restoreDomainsForTest(mapping data)
{
    object persistence = clone_object("/lib/realizations/player.c");
    loadDomains(data, persistence);
    destruct(persistence);
}

/////////////////////////////////////////////////////////////////////////////
public mapping snapshotTraderForTest()
{
    return sendTrader();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public void restoreTraderForTest(mapping data)
{
    object persistence = clone_object("/lib/realizations/player.c");
    loadTrader(data, persistence);
    destruct(persistence);
}

/////////////////////////////////////////////////////////////////////////////
public void restoreFactionsForTest(mapping data)
{
    if (mappingp(data) && mappingp(data["factions"]))
    {
        foreach (string faction, mapping state in data["factions"])
        {
            if (mappingp(state) && intp(state["reputation"]))
            {
                updateFactionDisposition(faction, state["reputation"], 1);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public int makeHullConstructionProjectDueForTest(string requestId)
{
    return makeHullConstructionProjectDueForTesting(requestId);
}

/////////////////////////////////////////////////////////////////////////////
public int makeDomainProjectDueForTest(string location, string element)
{
    return makeDomainProjectDueForTesting(location, element);
}



/////////////////////////////////////////////////////////////////////////////
public string caughtGmcp()
{
    return sizeof(gmcpFrames) ? gmcpFrames[<1] : 0;
}

/////////////////////////////////////////////////////////////////////////////
public string *caughtGmcpFrames()
{
    return gmcpFrames + ({ });
}

/////////////////////////////////////////////////////////////////////////////
public void clearCaughtGmcp()
{
    gmcpFrames = ({ });
}

/////////////////////////////////////////////////////////////////////////////
public void failWarehouseCargoInsertionForTest(int value)
{
    failWarehouseCargoInsertion = value;
}

/////////////////////////////////////////////////////////////////////////////
public void failLocalMarketSettlementForTest(int value)
{
    failLocalMarketSettlement = value;
}

/////////////////////////////////////////////////////////////////////////////
public void loseLocalMarketSettlementResponseForTest(int value)
{
    loseLocalMarketSettlementResponse = value;
}

/////////////////////////////////////////////////////////////////////////////
public void failContractDeliverySettlementForTest(int value)
{
    failContractDeliverySettlement = value;
}

/////////////////////////////////////////////////////////////////////////////
public void loseContractDeliverySettlementResponseForTest(int value)
{
    loseContractDeliverySettlementResponse = value;
}

/////////////////////////////////////////////////////////////////////////////
public mapping queryContractDeliverySettlement(string operationId)
{
    mapping ret = ([]);
    if (member(contractDeliveryReceipts, operationId))
    {
        ret = contractDeliveryReceipts[operationId] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping settleContractDelivery(string operationId,
    string contractId, int previousDelivered, int deliveredQuantity,
    int resultingDelivered, int reward, int closed)
{
    mapping ret = ([]);
    if (member(contractDeliveryReceipts, operationId))
    {
        ret = contractDeliveryReceipts[operationId] + ([]);
    }
    else if (!failContractDeliverySettlement)
    {
        ret = ([
            "settled": 1,
            "player": lower_case(RealName()),
            "contract id": lower_case(contractId),
            "previous delivered": previousDelivered,
            "delivered quantity": deliveredQuantity,
            "resulting delivered": resultingDelivered,
            "reward": reward,
            "closed": closed
        ]);
        contractDeliveryReceipts[operationId] = ret + ([]);
        if (loseContractDeliverySettlementResponse)
        {
            loseContractDeliverySettlementResponse = 0;
            ret = ([]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void markContractDeliveryUncertain(string operationId)
{
}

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
    mapping ret = ([]);
    if (member(localMarketReceipts, quoteId))
    {
        ret = localMarketReceipts[quoteId] + ([]);
    }
    else if (!failLocalMarketSettlement)
    {
        mapping market = port->settleLocalMarketStock(port->getPortName(),
            item, quoteId, action, quantity, total, expectedRevision,
            expectedStock, expectedBudget, target, newStock, newBudget);
        if (mappingp(market) && market["settled"])
        {
            ret = ([
                "settled": 1,
                "player": lower_case(Name()),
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
            if (loseLocalMarketSettlementResponse)
            {
                loseLocalMarketSettlementResponse = 0;
                ret = ([]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void markLocalMarketSettlementUncertain(string quoteId)
{
}

/////////////////////////////////////////////////////////////////////////////
public int insertCargoForWarehouseTransfer(object vehicle, string item,
    int quantity)
{
    int result = 0;
    if (objectp(vehicle))
    {
        if (failWarehouseCargoInsertion)
        {
            vehicle->addCargo(item, quantity);
        }
        else
        {
            result = vehicle->addCargo(item, quantity);
        }
    }
    return result;
}
