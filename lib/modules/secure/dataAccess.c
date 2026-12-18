//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/modules/secure/dataServices/dataService.c";
virtual inherit "/lib/modules/secure/dataServices/basicPlayerDataService.c";
virtual inherit "/lib/modules/secure/dataServices/materialAttributesDataService.c";
virtual inherit "/lib/modules/secure/dataServices/guildDataService.c";
virtual inherit "/lib/modules/secure/dataServices/questDataService.c";
virtual inherit "/lib/modules/secure/dataServices/researchDataService.c";
virtual inherit "/lib/modules/secure/dataServices/skillsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/traitsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/inventoryDataService.c";
virtual inherit "/lib/modules/secure/dataServices/factionsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/combatStatisticsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/wizardDataService.c";
virtual inherit "/lib/modules/secure/dataServices/conversationsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/stateDataService.c";
virtual inherit "/lib/modules/secure/dataServices/settingsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/domainsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/experiencesDataService.c";
virtual inherit "/lib/modules/secure/dataServices/relationshipsDataService.c";
virtual inherit "/lib/modules/secure/dataServices/sharedCampaignDataService.c";

/////////////////////////////////////////////////////////////////////////////
private nomask void verifyPlayerSaveStep(int dbHandle, string operation)
{
    string error = db_error(dbHandle);
    if (error)
    {
        raise_error(sprintf("Player save failed during %s: %s\n",
            operation, error));
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int savePlayerDataContents(int dbHandle, mapping playerData)
{
    int playerId = saveBasicPlayerData(dbHandle, playerData);
    verifyPlayerSaveStep(dbHandle, "basic player data");
    saveBiologicalData(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "biological data");
    saveCombatData(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "combat data");
    saveMaterialAttributes(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "material attributes");
    saveGuildData(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "guild data");
    saveQuestData(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "quest data");
    saveResearch(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "research data");
    saveResearchChoices(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "research choices");
    saveOpenResearchTrees(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "research trees");
    saveCompositeResearch(dbHandle, playerData);
    verifyPlayerSaveStep(dbHandle, "composite research");
    saveConstructedResearch(dbHandle, playerData);
    verifyPlayerSaveStep(dbHandle, "constructed research");
    saveSkills(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "skills");
    saveTraits(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "traits");
    saveFactions(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "factions");
    saveWizardLevel(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "wizard data");
    saveSettings(dbHandle, playerData);
    verifyPlayerSaveStep(dbHandle, "settings");
    savePlayerDomainData(dbHandle, playerData["name"], playerData);
    verifyPlayerSaveStep(dbHandle, "domain data");
    saveInventory(dbHandle, playerId, playerData);
    verifyPlayerSaveStep(dbHandle, "inventory");
    return playerId;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPlayerData(string name)
{
    mapping data = (["name": name]);
    if (name == "guest")
    {
        data["is guest"] = 1;
        data["location"] = StartLocation();
    }
    else
    {
        if (canAccessDatabase(previous_object()))
        {
            int dbHandle = connect();
            data += getBasicPlayerData(name, dbHandle);

            if (member(data, "playerId"))
            {
                data += getGuildData(data["playerId"], dbHandle);
                data += getMaterialAttributes(data["playerId"], dbHandle);
                data += getQuestData(data["playerId"], dbHandle);
                data += getResearch(data["playerId"], dbHandle);
                data += getResearchMentorships(data["playerId"], dbHandle);
                data += getResearchChoices(data["playerId"], dbHandle);
                data += getOpenResearchTrees(data["playerId"], dbHandle);
                data += getCompositeResearch(data["playerId"], dbHandle);
                data += getConstructedResearch(data["playerId"], dbHandle);
                data += getSkills(data["playerId"], dbHandle);
                data += getTraits(data["playerId"], dbHandle);
                data += getTemporaryTraits(data["playerId"], dbHandle);
                data += getFactions(data["playerId"], dbHandle);
                data += getWizardLevel(data["playerId"], dbHandle);
                data += getPlayerSettings(dbHandle, name);
                data += getRuntimePlayerDomainData(name, dbHandle);
                data += getInventory(data["playerId"], dbHandle);
                data += getRelationships(data["playerId"], dbHandle, name);
            }

            disconnect(dbHandle);
        }
        else
        {
            write("This is where a stern message about trying to circumvent "
                "security should probably go: " + program_name(previous_object()) + "\n");
        }
    }
    return data + ([]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping savePlayerDataOutcome(mapping playerData)
{
    mapping ret = ([ "status": 1, "failure": "" ]);

    if (member(playerData, "name") && playerData["name"] != "" &&
        (!member(playerData, "is guest") || !playerData["is guest"]))
    {
        int dbHandle = 0;
        mixed failure = catch(dbHandle = connect(); nolog);
        int hasDomainRevision =
            member(playerData, "runtime domain revision");
        mixed originalDomainRevision =
            playerData["runtime domain revision"];

        if (failure || !dbHandle)
        {
            ret["status"] = 0;
            ret["failure"] = sprintf("Could not connect to save player data: "
                "%O", failure);
        }
        else
        {
            mixed startFailure = catch(
                db_exec(dbHandle, "start transaction;"); nolog);
            if (startFailure)
            {
                failure = startFailure;
            }
            else
            {
                failure = db_error(dbHandle);
            }

            int playerId = 0;
            if (!failure)
            {
                failure = catch(
                    playerId = savePlayerDataContents(dbHandle, playerData);
                    nolog);
            }
            if (!failure)
            {
                failure = catch(
                    saveResearchMentorships(dbHandle, playerId, playerData),
                    verifyPlayerSaveStep(dbHandle, "research mentorships"),
                    saveExperiences(dbHandle, playerId, playerData),
                    verifyPlayerSaveStep(dbHandle, "experiences"),
                    saveRelationships(dbHandle, playerId, playerData),
                    verifyPlayerSaveStep(dbHandle, "relationships");
                    nolog);
            }

            if (!failure)
            {
                mixed commitFailure = catch(
                    db_exec(dbHandle, "commit;"); nolog);
                string commitError = db_error(dbHandle);
                if (commitFailure || commitError)
                {
                    failure = sprintf("Player data commit outcome is "
                        "uncertain: %O %s", commitFailure, commitError);
                    ret["status"] = -1;
                }
            }

            if (failure && ret["status"] != -1)
            {
                mixed rollbackFailure = catch(
                    db_exec(dbHandle, "rollback;"); nolog);
                string rollbackError = db_error(dbHandle);
                ret["status"] = (rollbackFailure || rollbackError) ?
                    -1 : 0;
            }
            else if (ret["status"] == -1)
            {
                catch(db_exec(dbHandle, "rollback;"); nolog);
            }

            if (ret["status"] != 1)
            {
                if (hasDomainRevision)
                {
                    playerData["runtime domain revision"] =
                        originalDomainRevision;
                }
                else
                {
                    m_delete(playerData, "runtime domain revision");
                }
            }
            ret["failure"] = failure;
            db_close(dbHandle);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int savePlayerDataWithOutcome(mapping playerData)
{
    int ret = 0;
    if (canAccessDatabase(previous_object()))
    {
        mapping result = savePlayerDataOutcome(playerData);
        ret = result["status"];
    }
    else
    {
        raise_error("Unauthorized player data save.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void savePlayerData(mapping playerData)
{
    if (canAccessDatabase(previous_object()))
    {
        mapping result = savePlayerDataOutcome(playerData);
        if (result["status"] != 1)
        {
            raise_error(sprintf("%s\n", result["failure"]));
        }
    }
    else
    {
        write("This is where a stern message about trying to circumvent "
            "security should probably go: " + program_name(previous_object()) +
            "\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping settleLocalMarketOrderData(mapping playerData,
    string portName, string commodity, string quoteId, string action,
    int quantity, int total, int expectedRevision, int expectedStock,
    int expectedBudget, int target, int newStock, int newBudget,
    int authorized)
{
    mapping ret = ([]);
    string player = mappingp(playerData) &&
        member(playerData, "name") ? playerData["name"] : "";

    if (!authorized)
    {
        raise_error("Unauthorized local market settlement request.\n");
    }
    else if (!stringp(player) || !sizeof(player) || sizeof(player) > 40 ||
        !stringp(portName) || !sizeof(portName) || sizeof(portName) > 128 ||
        (!stringp(commodity) || !sizeof(commodity) ||
            sizeof(commodity) > 256) ||
        (!stringp(quoteId) || !sizeof(quoteId) || sizeof(quoteId) > 512) ||
        !stringp(action) || member(({ "buy", "sell" }), action) < 0 ||
        quantity <= 0 || total <= 0 || expectedRevision < 0 ||
        expectedStock < 0 || expectedBudget < 0 || target <= 0 ||
        newStock < 0 || newBudget < 0 ||
        !mappingp(playerData["holdings"]) ||
        !mappingp(playerData["henchmen"]) ||
        !mappingp(playerData["trader"]) ||
        !sizeof(playerData["trader"]) ||
        !member(playerData, "runtime domain revision") ||
        to_int(playerData["runtime domain revision"]) < 0)
    {
        raise_error("Invalid local market settlement request or snapshot.\n");
    }
    else
    {
        string snapshot = serializeRuntimeDomainSnapshot(playerData);
        if (snapshot == "")
        {
            raise_error("Could not encode local market player snapshot.\n");
        }
        else
        {
            int dbHandle = connect();
            if (!dbHandle || db_error(dbHandle))
            {
                raise_error(sprintf("Could not connect to settle local "
                    "market order: %s\n", db_error(dbHandle)));
            }

            string query = sprintf("call settleLocalMarketOrder('%s',"
                "'%s','%s','%s','%s',%d,%d,%d,%d,%d,%d,%d,%d,%d,'%s');",
                sanitizeString(player), sanitizeString(portName),
                sanitizeString(commodity), sanitizeString(quoteId),
                sanitizeString(action), quantity, total,
                expectedRevision, expectedStock, expectedBudget, target,
                newStock, newBudget,
                to_int(playerData["runtime domain revision"]),
                sanitizeString(snapshot));
            mixed failure = catch(db_exec(dbHandle, query); nolog);
            if (!failure && db_error(dbHandle))
            {
                failure = db_error(dbHandle);
            }
            mixed result = 0;
            if (!failure)
            {
                failure = catch(result = db_fetch(dbHandle); nolog);
                if (!failure && (!result || sizeof(result) < 13 ||
                    db_error(dbHandle)))
                {
                    failure = db_error(dbHandle);
                    if (!failure)
                    {
                        failure = "Invalid local market settlement result";
                    }
                }
            }
            disconnect(dbHandle);

            if (failure)
            {
                raise_error(sprintf("Could not settle local market order "
                    "%s: %O\n", quoteId, failure));
            }
            else
            {
                if (member(({ 0, 1 }), to_int(result[0])) < 0 ||
                    (to_int(result[0]) &&
                        (!stringp(result[1]) || !stringp(result[2]) ||
                            !stringp(result[3]) ||
                            member(({ "buy", "sell" }),
                                convertString(result[4])) < 0 ||
                            to_int(result[5]) <= 0 ||
                            to_int(result[6]) <= 0 ||
                            to_int(result[7]) < 0 ||
                            to_int(result[8]) <= 0 ||
                            to_int(result[9]) <= 0 ||
                            to_int(result[10]) < 0 ||
                            to_int(result[11]) < 0 ||
                            to_int(result[12]) < 0)))
                {
                    raise_error(sprintf("Invalid local market settlement "
                        "result for %s.\n", quoteId));
                }
                ret = ([
                    "settled": to_int(result[0]),
                    "player": convertString(result[1]),
                    "port": convertString(result[2]),
                    "commodity": convertString(result[3]),
                    "action": convertString(result[4]),
                    "quantity": to_int(result[5]),
                    "total": to_int(result[6]),
                    "stock": to_int(result[7]),
                    "target": to_int(result[8]),
                    "revision": to_int(result[9]),
                    "old budget": to_int(result[10]),
                    "budget": to_int(result[11]),
                    "runtime domain revision": to_int(result[12])
                ]);
                if (ret["settled"])
                {
                    playerData["runtime domain revision"] =
                        ret["runtime domain revision"];
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping settleLocalMarketOrder(mapping playerData,
    string portName, string commodity, string quoteId, string action,
    int quantity, int total, int expectedRevision, int expectedStock,
    int expectedBudget, int target, int newStock, int newBudget)
{
    return settleLocalMarketOrderData(playerData, portName, commodity,
        quoteId, action, quantity, total, expectedRevision, expectedStock,
        expectedBudget, target, newStock, newBudget,
        canAccessDatabase(previous_object()));
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping settleRecurringLocalMarketOrderForDueWork(
    mapping playerData, string portName, string commodity, string quoteId,
    string action, int quantity, int total, int expectedRevision,
    int expectedStock, int expectedBudget, int target, int newStock,
    int newBudget)
{
    int authorized = program_name(previous_object()) ==
        "/lib/services/dueWorkService.c";

    return settleLocalMarketOrderData(playerData, portName, commodity,
        quoteId, action, quantity, total, expectedRevision, expectedStock,
        expectedBudget, target, newStock, newBudget, authorized);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping settleContractDelivery(mapping playerData,
    string operationId, string contractId, int previousDelivered,
    int deliveredQuantity, int resultingDelivered, int reward, int closed)
{
    mapping ret = ([]);
    string player = mappingp(playerData) &&
        member(playerData, "name") ? playerData["name"] : "";
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized contract delivery settlement request.\n");
    }
    else if (!stringp(player) || !sizeof(player) || sizeof(player) > 40 ||
        !stringp(operationId) || !sizeof(operationId) ||
        sizeof(operationId) > 512 || !stringp(contractId) ||
        !sizeof(contractId) || sizeof(contractId) > 512 ||
        previousDelivered < 0 || deliveredQuantity <= 0 ||
        resultingDelivered != previousDelivered + deliveredQuantity ||
        reward < 0 || member(({ 0, 1 }), closed) < 0 ||
        !mappingp(playerData["holdings"]) ||
        !mappingp(playerData["henchmen"]) ||
        !member(playerData, "runtime domain revision") ||
        to_int(playerData["runtime domain revision"]) < 0)
    {
        raise_error("Invalid contract delivery settlement request.\n");
    }
    else
    {
        if (!mappingp(playerData["trader"]))
        {
            playerData["trader"] = ([]);
        }
        string snapshot = serializeRuntimeDomainSnapshot(playerData);
        if (!stringp(snapshot) || !sizeof(snapshot))
        {
            raise_error("Could not encode contract delivery snapshot.\n");
        }
        else
        {
            int dbHandle = connect();
            if (!dbHandle || db_error(dbHandle))
            {
                raise_error(sprintf("Could not connect to settle contract "
                    "delivery: %s\n", db_error(dbHandle)));
            }

            string query = sprintf("call settleContractDelivery('%s',"
                "'%s','%s',%d,%d,%d,%d,%d,%d,'%s');",
                sanitizeString(player), sanitizeString(operationId),
                sanitizeString(contractId), previousDelivered,
                deliveredQuantity, resultingDelivered, reward, closed,
                to_int(playerData["runtime domain revision"]),
                sanitizeString(snapshot));
            mixed failure = catch(db_exec(dbHandle, query); nolog);
            if (!failure && db_error(dbHandle))
            {
                failure = db_error(dbHandle);
            }
            mixed result = 0;
            if (!failure)
            {
                failure = catch(result = db_fetch(dbHandle); nolog);
                if (!failure && (!result || sizeof(result) < 9 ||
                    db_error(dbHandle)))
                {
                    failure = db_error(dbHandle);
                    if (!failure)
                    {
                        failure = "Invalid contract delivery result";
                    }
                }
            }
            disconnect(dbHandle);

            if (failure)
            {
                raise_error(sprintf("Could not settle contract delivery "
                    "%s: %O\n", operationId, failure));
            }
            else if (member(({ 0, 1 }), to_int(result[0])) < 0)
            {
                raise_error(sprintf("Invalid contract delivery result for "
                    "%s.\n", operationId));
            }
            else
            {
                ret = ([
                    "settled": to_int(result[0]),
                    "player": stringp(result[1]) ?
                        convertString(result[1]) : "",
                    "contract id": stringp(result[2]) ?
                        convertString(result[2]) : "",
                    "previous delivered": to_int(result[3]),
                    "delivered quantity": to_int(result[4]),
                    "resulting delivered": to_int(result[5]),
                    "reward": to_int(result[6]),
                    "closed": to_int(result[7]),
                    "runtime domain revision": to_int(result[8])
                ]);
                if (ret["settled"])
                {
                    playerData["runtime domain revision"] =
                        ret["runtime domain revision"];
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping queryContractDeliverySettlement(string playerName,
    string operationId)
{
    mapping ret = ([]);
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized contract delivery receipt query.\n");
    }
    else if (!stringp(playerName) || !sizeof(playerName) ||
        sizeof(playerName) > 40 || !stringp(operationId) ||
        !sizeof(operationId) || sizeof(operationId) > 512)
    {
        raise_error("Invalid contract delivery receipt query.\n");
    }
    else
    {
        int dbHandle = connect();
        if (!dbHandle || db_error(dbHandle))
        {
            raise_error(sprintf("Could not connect to query contract "
                "delivery receipt: %s\n", db_error(dbHandle)));
        }

        string query = sprintf("select playerName, contractId, "
            "previousDelivered, deliveredQuantity, resultingDelivered, "
            "reward, closed, domainRevision from "
            "contractDeliverySettlements where operationId = '%s' and "
            "playerName = '%s';",
            sanitizeString(lower_case(operationId)),
            sanitizeString(lower_case(playerName)));
        mixed failure = catch(db_exec(dbHandle, query); nolog);
        if (!failure && db_error(dbHandle))
        {
            failure = db_error(dbHandle);
        }
        mixed result = 0;
        if (!failure)
        {
            failure = catch(result = db_fetch(dbHandle); nolog);
            if (!failure && db_error(dbHandle))
            {
                failure = db_error(dbHandle);
            }
        }
        disconnect(dbHandle);

        if (failure)
        {
            raise_error(sprintf("Could not query contract delivery receipt "
                "%s: %O\n", operationId, failure));
        }
        else if (result)
        {
            if (sizeof(result) < 8 || !stringp(result[0]) ||
                !stringp(result[1]) || to_int(result[2]) < 0 ||
                to_int(result[3]) <= 0 ||
                to_int(result[4]) != to_int(result[2]) +
                    to_int(result[3]) ||
                to_int(result[5]) < 0 ||
                member(({ 0, 1 }), to_int(result[6])) < 0 ||
                to_int(result[7]) <= 0)
            {
                raise_error(sprintf("Invalid contract delivery receipt "
                    "for %s.\n", operationId));
            }
            ret = ([
                "settled": 1,
                "player": convertString(result[0]),
                "contract id": convertString(result[1]),
                "previous delivered": to_int(result[2]),
                "delivered quantity": to_int(result[3]),
                "resulting delivered": to_int(result[4]),
                "reward": to_int(result[5]),
                "closed": to_int(result[6]),
                "runtime domain revision": to_int(result[7])
            ]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping completeSharedCampaignAndSaveRuntimeDomainSnapshot(
    string player, mapping playerData, string campaignId,
    int expectedCampaignRevision, mapping payload)
{
    mapping ret = 0;
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized shared campaign completion request.\n");
    }
    else if (!stringp(player) || !sizeof(player) || sizeof(player) > 40 ||
        !mappingp(playerData) || !mappingp(playerData["holdings"]) ||
        !mappingp(playerData["henchmen"]) ||
        !intp(playerData["runtime domain revision"]) ||
        playerData["runtime domain revision"] < 0)
    {
        raise_error("Invalid shared campaign snapshot request.\n");
    }
    else
    {
        if (!mappingp(playerData["trader"]))
        {
            playerData["trader"] = ([]);
        }
        string snapshot = serializeRuntimeDomainSnapshot(playerData);
        if (!stringp(snapshot) || !sizeof(snapshot))
        {
            raise_error("Runtime domain snapshot is not serializable.\n");
        }
        else
        {
            ret = completeSharedCampaignWithRuntimeDomainSnapshot(
                campaignId, expectedCampaignRevision, player,
                playerData["runtime domain revision"], snapshot, payload);
            if (mappingp(ret))
            {
                playerData["runtime domain revision"]++;
                ret["runtime domain revision"] =
                    playerData["runtime domain revision"];
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping advanceSharedCampaignAndSaveRuntimeDomainSnapshot(
    string player, mapping playerData, string campaignId,
    int expectedCampaignRevision, mapping payload)
{
    mapping ret = 0;
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized shared campaign advancement request.\n");
    }
    else if (!stringp(player) || !sizeof(player) || sizeof(player) > 40 ||
        !mappingp(playerData) || !mappingp(playerData["holdings"]) ||
        !mappingp(playerData["henchmen"]) ||
        !intp(playerData["runtime domain revision"]) ||
        playerData["runtime domain revision"] < 0 ||
        !mappingp(payload) || payload["phase"] != "orders")
    {
        raise_error("Invalid shared campaign advancement request.\n");
    }
    else
    {
        if (!mappingp(playerData["trader"]))
        {
            playerData["trader"] = ([]);
        }
        string snapshot = serializeRuntimeDomainSnapshot(playerData);
        if (!stringp(snapshot) || !sizeof(snapshot))
        {
            raise_error("Runtime domain snapshot is not serializable.\n");
        }
        else
        {
            ret = advanceSharedCampaignWithRuntimeDomainSnapshot(
                campaignId, expectedCampaignRevision, player,
                playerData["runtime domain revision"], snapshot, payload);
            if (mappingp(ret))
            {
                playerData["runtime domain revision"]++;
                ret["runtime domain revision"] =
                    playerData["runtime domain revision"];
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping queryLocalMarketSettlement(string playerName,
    string quoteId)
{
    mapping ret = ([]);
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized local market receipt query.\n");
    }
    else if (!stringp(playerName) || !sizeof(playerName) ||
        sizeof(playerName) > 40 || !stringp(quoteId) ||
        !sizeof(quoteId) || sizeof(quoteId) > 512)
    {
        raise_error("Invalid local market receipt query.\n");
    }
    else
    {
        int dbHandle = connect();
        if (!dbHandle || db_error(dbHandle))
        {
            raise_error(sprintf("Could not connect to query local market "
                "receipt: %s\n", db_error(dbHandle)));
        }

        string query = sprintf("select playerName, portName, commodity, "
            "`action`, quantity, total, newStock, target, resultingRevision, "
            "oldBudget, newBudget, domainRevision "
            "from localMarketSettlements where quoteId = '%s' and "
            "playerName = '%s';", sanitizeString(lower_case(quoteId)),
            sanitizeString(lower_case(playerName)));
        mixed failure = catch(db_exec(dbHandle, query); nolog);
        if (!failure && db_error(dbHandle))
        {
            failure = db_error(dbHandle);
        }
        mixed result = 0;
        if (!failure)
        {
            failure = catch(result = db_fetch(dbHandle); nolog);
            if (!failure && db_error(dbHandle))
            {
                failure = db_error(dbHandle);
            }
        }
        disconnect(dbHandle);

        if (failure)
        {
            raise_error(sprintf("Could not query local market receipt %s: "
                "%O\n", quoteId, failure));
        }
        else if (result)
        {
            if (sizeof(result) < 12 || !stringp(result[0]) ||
                !stringp(result[1]) || !stringp(result[2]) ||
                !stringp(result[3]) || to_int(result[4]) <= 0 ||
                to_int(result[5]) <= 0 || to_int(result[6]) < 0 ||
                to_int(result[7]) <= 0 || to_int(result[8]) <= 0 ||
                to_int(result[9]) < 0 || to_int(result[10]) < 0 ||
                to_int(result[11]) < 0)
            {
                raise_error(sprintf("Invalid local market receipt for %s.\n",
                    quoteId));
            }
            else
            {
                ret = ([
                    "settled": 1,
                    "player": convertString(result[0]),
                    "port": convertString(result[1]),
                    "commodity": convertString(result[2]),
                    "action": convertString(result[3]),
                    "quantity": to_int(result[4]),
                    "total": to_int(result[5]),
                    "stock": to_int(result[6]),
                    "target": to_int(result[7]),
                    "revision": to_int(result[8]),
                    "old budget": to_int(result[9]),
                    "budget": to_int(result[10]),
                    "runtime domain revision": to_int(result[11])
                ]);
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void checkInitialization(string name)
{
    string query = "select count(id) from users";

    int dbHandle = connect();
    db_exec(dbHandle, query);

    mixed result = db_fetch(dbHandle);

    if (result)
    {
        if (to_int(result[0]) <= 1)
        {
            query = sprintf("insert into players (name) values ('%s');", name);
            db_exec(dbHandle, query);
            result = db_fetch(dbHandle);

            query = sprintf("insert into wizards (playerId, typeId) "
                "values ((select id from players where name = '%s'), "
                "(select id from wizardTypes where type = 'owner'));", name);
            db_exec(dbHandle, query);
            result = db_fetch(dbHandle);

            printf(format("\n\n\x1b0;37;1mNOTICE: Since you are the first "
                "character to log on to this MUD, the owner account has "
                "been set up with your information. After you have gone "
                "through the player creation process, you must log out and "
                "log back in to use your wizardly powers.\x1b[0m\n\n", 78));
        }
    }
    disconnect(dbHandle);
}

/////////////////////////////////////////////////////////////////////////////
public nomask string playerType(string name)
{
    string ret = "player";

    checkInitialization(name);
    string query = sprintf("select wizardTypes.type from wizards "
        "inner join wizardTypes on wizards.typeId = wizardTypes.id "
        "inner join players on wizards.playerid = players.id "
        "where players.name = '%s'", sanitizeString(name));

    int dbHandle = connect();

    db_exec(dbHandle, query);

    mixed result = db_fetch(dbHandle);
    disconnect(dbHandle);

    if (result)
    {
        ret = result[0];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int playerExists(string name)
{
    int ret = 0;

    string query = sprintf("select players.id from players "
        "where players.name = '%s'", sanitizeString(name));

    int dbHandle = connect();

    db_exec(dbHandle, query);

    mixed result = db_fetch(dbHandle);
    disconnect(dbHandle);

    if (result)
    {
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void savePlayerDomains(string player, mapping data)
{
    int dbHandle = connect();
    int hasDomainRevision = member(data, "runtime domain revision");
    mixed originalDomainRevision = data["runtime domain revision"];
    db_exec(dbHandle, "start transaction;");
    mixed failure = db_error(dbHandle);

    if (!failure)
    {
        failure = catch(savePlayerDomainData(dbHandle, player, data); nolog);
    }

    if (!failure)
    {
        db_exec(dbHandle, "commit;");
        if (db_error(dbHandle))
        {
            failure = db_error(dbHandle);
        }
    }

    if (failure)
    {
        db_exec(dbHandle, "rollback;");
        disconnect(dbHandle);
        if (hasDomainRevision)
        {
            data["runtime domain revision"] = originalDomainRevision;
        }
        else
        {
            m_delete(data, "runtime domain revision");
        }
        raise_error(sprintf("Could not save player domain data: %s\n",
            failure));
    }
    else
    {
        disconnect(dbHandle);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int claimResourceSiteAndSaveRuntimeDomainSnapshot(
    string player, string siteIdentity, string resourceId, string holding,
    mapping data)
{
    int ret = 0;
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized resource site claim request.\n");
    }
    else if (stringp(player) && stringp(siteIdentity) &&
        stringp(resourceId) && stringp(holding) && mappingp(data))
    {
        int dbHandle = connect();
        int hasRevision = member(data, "runtime domain revision");
        mixed originalRevision = data["runtime domain revision"];
        mixed failure = catch(ret = claimRuntimeResourceSite(dbHandle,
            player, siteIdentity, resourceId, holding, data); nolog);

        if (failure)
        {
            if (hasRevision)
            {
                data["runtime domain revision"] = originalRevision;
            }
            else
            {
                m_delete(data, "runtime domain revision");
            }
            disconnect(dbHandle);
            raise_error(sprintf("Could not claim resource site: %O\n",
                failure));
        }
        disconnect(dbHandle);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getResourceSiteClaimOwner(string siteIdentity)
{
    string ret = 0;
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized resource site claim lookup.\n");
    }
    else if (stringp(siteIdentity) && sizeof(siteIdentity))
    {
        int dbHandle = connect();
        mixed failure = catch(ret = runtimeResourceSiteOwner(dbHandle,
            siteIdentity); nolog);
        disconnect(dbHandle);
        if (failure)
        {
            raise_error(sprintf("Could not query resource site claim: %O\n",
                failure));
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int consumeResourceSiteReserveForManualHarvest(
    string siteIdentity, string resourceId)
{
    int ret = 0;
    int authorized = canAccessDatabase(previous_object());

    if (!authorized)
    {
        raise_error("Unauthorized manual resource-site harvest request.\n");
    }
    else if (stringp(siteIdentity) && sizeof(siteIdentity) <= 512 &&
        stringp(resourceId) && sizeof(resourceId) <= 128)
    {
        int dbHandle = connect();
        db_exec(dbHandle, "start transaction;");
        mixed failure = db_error(dbHandle);

        if (!failure)
        {
            string query = sprintf("select players.name, claims.resourceId, "
                "claims.holding from runtimeResourceSiteClaims claims "
                "inner join players on players.id = claims.ownerPlayerId "
                "where claims.siteIdentity = '%s' for update;",
                sanitizeString(siteIdentity));
            db_exec(dbHandle, query);
            mixed result = db_fetch(dbHandle);
            failure = db_error(dbHandle);

            if (!failure && result && sizeof(result) >= 3)
            {
                string owner = result[0] ?
                    convertString(result[0]) : 0;
                string claimedResource = result[1] ?
                    convertString(result[1]) : 0;
                string holding = result[2] ?
                    convertString(result[2]) : 0;

                if (stringp(owner) && sizeof(owner) <= 40 &&
                    claimedResource == resourceId &&
                    stringp(holding) && sizeof(holding) <= 128)
                {
                    mapping data = getRuntimePlayerDomainData(owner,
                        dbHandle);
                    mapping holdings = mappingp(data["holdings"]) ?
                        data["holdings"] : ([]);
                    mapping holdingData = mappingp(holdings[holding]) ?
                        holdings[holding] : 0;
                    mapping orders = mappingp(holdingData) &&
                        mappingp(holdingData["resource site work orders"]) ?
                        holdingData["resource site work orders"] : ([]);
                    mapping order = mappingp(orders[siteIdentity]) ?
                        orders[siteIdentity] : 0;

                    if (mappingp(order) &&
                        order["site identity"] == siteIdentity &&
                        order["resource id"] == resourceId &&
                        intp(order["source remaining"]) &&
                        order["source remaining"] > 0)
                    {
                        order["source remaining"]--;
                        failure = catch(
                            saveResourceSiteRuntimeDomainSnapshot(dbHandle,
                                owner, data); nolog);
                        if (!failure)
                        {
                            failure = db_error(dbHandle);
                            ret = !failure;
                        }
                    }
                }
            }
        }

        if (!failure && ret)
        {
            db_exec(dbHandle, "commit;");
            failure = db_error(dbHandle);
        }
        if (failure || !ret)
        {
            db_exec(dbHandle, "rollback;");
        }
        disconnect(dbHandle);

        if (failure)
        {
            raise_error(sprintf("Could not reserve a manual resource-site "
                "harvest: %s\n", failure));
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mixed *getRuntimeDomainDueWorkBatch(int afterPlayerId,
    int batchSize)
{
    mixed *ret = ({});
    mixed *owners = ({});
    int dbHandle = connect();

    if (program_name(previous_object()) !=
        "/lib/services/dueWorkService.c")
    {
        disconnect(dbHandle);
        raise_error("Unauthorized due-work batch request.\n");
    }

    if (afterPlayerId < 0)
    {
        afterPlayerId = 0;
    }
    if (batchSize < 1 || batchSize > 64)
    {
        batchSize = 32;
    }

    string query = sprintf("select players.id, players.name from players "
        "where players.id > %d and exists (select 1 from npcs "
        "where npcs.playerid = players.id and npcs.fileName = "
        "'@runtime-domain-state@') order by players.id limit %d;",
        afterPlayerId, batchSize);
    db_exec(dbHandle, query);

    mixed result = db_fetch(dbHandle);
    while (result)
    {
        owners += ({ ([ "player id": to_int(result[0]),
            "name": convertString(result[1]) ]) });
        result = db_fetch(dbHandle);
    }

    if (db_error(dbHandle))
    {
        string error = db_error(dbHandle);
        disconnect(dbHandle);
        raise_error(sprintf("Could not query due-work owners: %s\n", error));
    }

    foreach (mapping owner in owners)
    {
        mapping data = ([]);
        mixed loadError = catch(data =
            getRuntimePlayerDomainData(owner["name"], dbHandle); nolog);
        if (loadError)
        {
            ret += ({ ([
                "player id": owner["player id"],
                "name": owner["name"],
                "due work load error": sprintf("%O", loadError)
            ]) });
        }
        else
        {
            data["player id"] = owner["player id"];
            data["name"] = owner["name"];
            ret += ({ data });
        }
    }

    disconnect(dbHandle);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int saveRuntimeDomainSnapshotForDueWork(string player,
    mapping data)
{
    int ret = 0;
    int dbHandle = connect();

    if (program_name(previous_object()) !=
        "/lib/services/dueWorkService.c")
    {
        disconnect(dbHandle);
        raise_error("Unauthorized due-work snapshot save.\n");
    }

    if (stringp(player) && sizeof(player) && mappingp(data) &&
        intp(data["runtime domain revision"]) &&
        data["runtime domain revision"] >= 0)
    {
        db_exec(dbHandle, "start transaction;");
        mixed failure = db_error(dbHandle);
        if (!failure)
        {
            failure = catch(saveDueWorkRuntimeDomainSnapshot(dbHandle,
                player, data); nolog);
        }

        if (!failure && !db_error(dbHandle))
        {
            db_exec(dbHandle, "commit;");
            ret = !db_error(dbHandle);
        }

        if (!ret)
        {
            db_exec(dbHandle, "rollback;");
        }
    }

    disconnect(dbHandle);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getPlayerDomains(string player)
{
    int dbHandle = connect();
    mapping ret = getPlayerDomainData(player, dbHandle);
    disconnect(dbHandle);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void removeCompositeResearch(string player, string name,
    string constraint)
{
    int dbHandle = connect();
    removeCompositeResearchData(dbHandle, player, name, constraint);
    disconnect(dbHandle);
}

/////////////////////////////////////////////////////////////////////////////
public void removeSavedResearch(string player, string *research, string *trees)
{
    int dbHandle = connect();
    removeSavedResearchData(dbHandle, player, research, trees);
    disconnect(dbHandle);
}

/////////////////////////////////////////////////////////////////////////////
public void removeSavedGuild(string player, string guild)
{
    int dbHandle = connect();
    removeSavedGuildData(dbHandle, player, guild);
    disconnect(dbHandle);
}

/////////////////////////////////////////////////////////////////////////////
public void removeConstructedResearch(string player, string name,
    string constraint)
{
    int dbHandle = connect();
    removeConstructedResearchData(dbHandle, player, name, constraint);
    disconnect(dbHandle);
}
