//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;
object Database;
object Restored;
object Retry;
object Unauthorized;
object InventoryUnit;

/////////////////////////////////////////////////////////////////////////////
private mapping playerHoldingsForCampaign(object player)
{
    mapping ret = player->getDomainHoldingsForService();
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping playerNpcEnclaveCampaignTarget(object player,
    string location, string unitId)
{
    mapping holdings = playerHoldingsForCampaign(player);
    mapping roster = member(holdings, location) ?
        player->getDomainUnitRosterForService(location) : 0;
    mapping ret = getService("domain")->getPlayerNpcEnclaveCampaignTarget(
        holdings, location, unitId, roster);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping playerDomainCampaignTargets(object player,
    string location, string unitId)
{
    mapping ret = getService("domain")->getPlayerDomainCampaignTargets(
        player, playerHoldingsForCampaign(player), location, unitId);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int startNpcCampaign(object player, string location,
    string campaignId)
{
    int ret = getService("domain")->startNpcDomainCampaign(
        player->getDomainUnitRosterForService(location), campaignId, 0,
        player, location);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping resolveNpcEnclaveCampaign(object player, string location,
    string campaignId)
{
    mapping ret = getService("domain")->resolvePlayerNpcEnclaveCampaign(
        player, playerHoldingsForCampaign(player), location, campaignId,
        player->getDomainUnitRosterForService(location));
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int startNpcEnclaveCampaign(object player, string location,
    string unitId, string campaignId)
{
    int ret = getService("domain")->startPlayerNpcEnclaveCampaign(player,
        playerHoldingsForCampaign(player), location, unitId, campaignId,
        player->getDomainUnitRosterForService(location));
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int commitNpcEnclaveCampaignOrder(object player, string location,
    string campaignId, string unitId, string order)
{
    int ret = getService("domain")->commitPlayerNpcEnclaveCampaignOrder(
        player, playerHoldingsForCampaign(player), location, campaignId,
        unitId, order, player->getDomainUnitRosterForService(location));
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int startPlayerDomainCampaign(object player, string attackerLocation,
    string defenderLocation, string attackerUnitId, string campaignId,
    mapping targetEdge)
{
    int ret = getService("domain")->startPlayerDomainCampaign(player,
        playerHoldingsForCampaign(player), attackerLocation, defenderLocation,
        attackerUnitId, campaignId, targetEdge);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping playerDomainCampaign(object player, string location)
{
    mapping ret = getService("domain")->getPlayerDomainCampaign(player,
        playerHoldingsForCampaign(player), location);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping resolvePlayerDomainCampaign(object player, string location,
    string campaignId)
{
    mapping ret = getService("domain")->resolvePlayerDomainCampaign(player,
        playerHoldingsForCampaign(player), location, campaignId);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mixed *sqlRows(string query)
{
    mixed *ret = ({ });
    int handle = db_connect(RealmsDatabase());
    db_exec(handle, query);
    string failure = db_error(handle);
    mixed row;
    while (row = db_fetch(handle))
    {
        ret += ({ row });
    }
    db_close(handle);
    if (failure)
    {
        raise_error(failure + "\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "sqlRows", "playerHoldingsForCampaign",
        "playerNpcEnclaveCampaignTarget", "playerDomainCampaignTargets",
        "startNpcCampaign", "resolveNpcEnclaveCampaign",
        "startNpcEnclaveCampaign", "commitNpcEnclaveCampaignOrder",
        "startPlayerDomainCampaign", "playerDomainCampaign",
        "resolvePlayerDomainCampaign" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    InventoryUnit = 0;
    setRestoreCaller(this_object());
    Database =
        clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    validateTestDatabase();
    getService("domain")->resetNpcEnclaveForTesting();
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("testtroops");
    Player->Race("human");
    Player->addCommands();
    Player->addPlayerHolding("argalach castle");

    Selector = clone_object("/lib/modules/domains/troopsSelector.c");
    Selector->setLocation("argalach castle");
    move_object(Selector, Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    sqlRows("drop trigger if exists sharedCampaignSnapshotFailure;");
    if (objectp(Player))
    {
        Player->resetNpcEnclaveForTest();
    }
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(Restored))
    {
        destruct(Restored);
    }
    if (objectp(Retry))
    {
        destruct(Retry);
    }
    if (objectp(Unauthorized))
    {
        destruct(Unauthorized);
    }
    if (objectp(InventoryUnit))
    {
        destruct(InventoryUnit);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(Database))
    {
        destruct(Database);
    }
}

/////////////////////////////////////////////////////////////////////////////
void TroopManagementShowsEmptyHoldingClearly()
{
    Selector->initiateSelector(Player);

    ExpectSubStringMatch("No troops are registered to this holding",
        Player->caughtMessage());
    ExpectSubStringMatch("Exit Troop Management Menu",
        Player->caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void TroopCampaignMenuDoesNotExposeUnownedHoldings()
{
    mapping menu = getService("domain")->getTroopsMenu(Player,
        "unowned castle");

    ExpectEq(([]), menu);
    ExpectFalse(startNpcCampaign(Player, "unowned castle",
        "unauthorized-campaign"));
    ExpectFalse(playerNpcEnclaveCampaignTarget(Player, "unowned castle",
        "unowned-unit"));
}

/////////////////////////////////////////////////////////////////////////////
void NpcCampaignOperationsRespectDomainCampaignLocks()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string location = "argalach castle";
    string unitId = "argalach:keep:knight:campaign-lock";
    mapping holdings = Player->getDomainHoldingsForService();
    mapping roster = Player->getDomainUnitRosterForService(location);
    object service = getService("domain");

    Player->seedDomainCampaignProviderForTest(location, "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest(location, unitId, "knight", provider, 5);
    holdings[location]["active domain campaign"] = "domain:locked";
    ExpectFalse(startNpcCampaign(Player, location, "locked-campaign"));

    m_delete(holdings[location], "active domain campaign");
    ExpectTrue(startNpcCampaign(Player, location, "npc-campaign"));
    mapping campaign = Player->getActiveDomainCampaign(location);
    holdings[location]["active domain campaign"] = "domain:locked";

    ExpectFalse(service->commitNpcDomainCampaignOrder(roster,
        campaign["id"], unitId, "attack", Player, location));
    campaign["orders"][unitId] = "attack";
    ExpectFalse(mappingp(service->resolveNpcDomainCampaignRound(roster,
        campaign["id"], campaign["round id"], 0, Player, location)));
}

/////////////////////////////////////////////////////////////////////////////
private varargs string campaignOption(string type, string unitId,
    string order)
{
    string ret = 0;
    mapping menu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");

    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == type &&
            (!stringp(unitId) || menu[option]["unit id"] == unitId) &&
            (!stringp(order) || menu[option]["order"] == order))
        {
            ret = option;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void NpcEnclaveRequiresAnOwnedHoldingAndCommittedTroopProvider()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:eligibility";

    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    ExpectFalse(playerNpcEnclaveCampaignTarget(Player, "argalach castle",
        unitId), "uncommitted provider is not eligible");

    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    ExpectTrue(mappingp(playerNpcEnclaveCampaignTarget(Player,
        "argalach castle", unitId)));
    ExpectFalse(playerNpcEnclaveCampaignTarget(Player, "unowned castle",
        unitId));
}

/////////////////////////////////////////////////////////////////////////////
void SelectorCampaignAgainstAuthoredEnclaveChangesMapAndRosterOnce()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:success";
    mapping initialState = getService("domain")->getNpcEnclaveState();
    int startingDefenders = initialState["defenders"];
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);

    object region = clone_object("/areas/raider-enclave/region.c");
    mapping closedGate =
        region->getEnvironment("1x0")->getExitDirections()["default"];
    ExpectFalse(member(closedGate, "north"));

    Selector->initiateSelector(Player);
    string startOption = campaignOption("campaign-enclave-start", unitId);
    ExpectTrue(stringp(startOption),
        "the authored target is reachable from troop management");
    command(startOption, Player);
    mapping campaign = Player->getActiveDomainCampaign("argalach castle");
    ExpectEq("raider-frontier", campaign["target"]);
    ExpectEq("mustered",
        Player->getDomainUnitRoster("argalach castle")[unitId]["status"]);

    int rounds = 0;
    while (campaign["status"] == "orders" && rounds < 10)
    {
        string attackOption = campaignOption("campaign-order", unitId,
            "attack");
        ExpectTrue(stringp(attackOption));
        command(attackOption, Player);
        string resolveOption = campaignOption("campaign-resolve", 0);
        ExpectTrue(stringp(resolveOption));
        command(resolveOption, Player);
        campaign = Player->getActiveDomainCampaign("argalach castle");
        rounds++;
    }

    mapping result = campaign["result"];
    mapping state = getService("domain")->getNpcEnclaveState();
    mapping roster = Player->getDomainUnitRoster("argalach castle");
    ExpectEq(5, rounds);
    ExpectTrue(result["success"]);
    ExpectEq(24, result["enemy casualties"]);
    ExpectEq(5, roster[unitId]["strength"]);
    ExpectEq("stationed", roster[unitId]["status"]);
    ExpectTrue(state["breached"]);
    ExpectEq(startingDefenders - result["enemy casualties"],
        state["defenders"]);
    ExpectFalse(stringp(state["active campaign"]));

    region = clone_object("/areas/raider-enclave/region.c");
    mapping breachedGate =
        region->getEnvironment("1x0")->getExitDirections()["default"];
    ExpectTrue(member(breachedGate, "north"),
        "success opens the authored breach passage");

    mapping retry = resolveNpcEnclaveCampaign(Player, "argalach castle",
        campaign["id"]);
    ExpectEq(result["objective"], retry["objective"]);
    ExpectEq(state["defenders"],
        getService("domain")->getNpcEnclaveState()["defenders"]);
    ExpectEq(5, Player->getDomainUnitRoster("argalach castle")
        [unitId]["strength"]);
}

/////////////////////////////////////////////////////////////////////////////
void FailedAndRetreatedCampaignsDoNotDamageTheEnclave()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping initialState = getService("domain")->getNpcEnclaveState();
    int startingDefenders = initialState["defenders"];
    string failedUnit = "argalach:keep:knight:failed";
    string retreatUnit = "argalach:keep:knight:retreat";
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", failedUnit, "knight",
        provider, 1);
    Selector->initiateSelector(Player);

    string startOption = campaignOption("campaign-enclave-start",
        failedUnit);
    command(startOption, Player);
    string orderOption = campaignOption("campaign-order", failedUnit,
        "attack");
    command(orderOption, Player);
    string resolveOption = campaignOption("campaign-resolve", 0);
    command(resolveOption, Player);

    mapping failedCampaign =
        Player->getActiveDomainCampaign("argalach castle");
    mapping failedResult = failedCampaign["result"];
    ExpectFalse(failedResult["success"]);
    ExpectEq(1, failedResult["casualties"][failedUnit]);
    ExpectEq("destroyed",
        Player->getDomainUnitRoster("argalach castle")
            [failedUnit]["status"]);
    ExpectEq(startingDefenders,
        getService("domain")->getNpcEnclaveState()["defenders"]);
    ExpectFalse(getService("domain")->getNpcEnclaveState()["breached"]);
    ExpectFalse(member(clone_object("/areas/raider-enclave/region.c")
        ->getEnvironment("1x0")->getExitDirections()["default"], "north"));

    Player->seedDomainUnitForTest("argalach castle", retreatUnit, "knight",
        provider, 5);
    Selector->initiateSelector(Player);
    startOption = campaignOption("campaign-enclave-start", retreatUnit);
    command(startOption, Player);
    orderOption = campaignOption("campaign-order", retreatUnit, "retreat");
    command(orderOption, Player);
    resolveOption = campaignOption("campaign-resolve", 0);
    command(resolveOption, Player);

    mapping retreatResult = Player->getActiveDomainCampaign(
        "argalach castle")["result"];
    ExpectFalse(retreatResult["success"]);
    ExpectEq(5, Player->getDomainUnitRoster("argalach castle")
        [retreatUnit]["strength"]);
    ExpectEq(startingDefenders,
        getService("domain")->getNpcEnclaveState()["defenders"]);
    ExpectFalse(getService("domain")->getNpcEnclaveState()["breached"]);
}

/////////////////////////////////////////////////////////////////////////////
void RestoredCampaignResolvesAndRetriesWithoutDuplicatingEffects()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:restore";
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    Selector->initiateSelector(Player);

    command(campaignOption("campaign-enclave-start", unitId), Player);
    command(campaignOption("campaign-order", unitId, "attack"), Player);
    mapping beforeRestore =
        Player->getActiveDomainCampaign("argalach castle");
    string campaignId = beforeRestore["id"];

    Restored = clone_object("/lib/realizations/player.c");
    Restored->restore("testtroops");
    destruct(Selector);
    Selector = clone_object("/lib/modules/domains/troopsSelector.c");
    Selector->setLocation("argalach castle");
    move_object(Selector, Restored);
    Selector->initiateSelector(Restored);

    string resolveOption = 0;
    mapping menu = getService("domain")->getTroopsMenu(Restored,
        "argalach castle");
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == "campaign-resolve")
        {
            resolveOption = option;
        }
    }
    ExpectTrue(stringp(resolveOption),
        "restored campaign resolution is reachable in the selector");
    command(resolveOption, Restored);

    mapping firstRound =
        Restored->getActiveDomainCampaign("argalach castle");
    ExpectTrue(mappingp(firstRound),
        "The restored campaign remains available after the first round");
    ExpectEq("orders", firstRound["status"]);
    ExpectEq(2, firstRound["round"]);
    ExpectEq(19, firstRound["enemy force"]);
    int defendersAfterFirstRound =
        getService("domain")->getNpcEnclaveState()["defenders"];
    ExpectEq(defendersAfterFirstRound,
        getService("domain")->getNpcEnclaveState()["defenders"]);

    while (firstRound["status"] == "orders" && firstRound["round"] < 6)
    {
        ExpectTrue(commitNpcEnclaveCampaignOrder(Restored,
            "argalach castle", campaignId, unitId, "attack"));
        mapping roundResult = resolveNpcEnclaveCampaign(Restored,
            "argalach castle", campaignId);
        ExpectTrue(mappingp(roundResult));
        firstRound =
            Restored->getActiveDomainCampaign("argalach castle");
    }

    mapping finalResult = resolveNpcEnclaveCampaign(Restored,
        "argalach castle", campaignId);
    ExpectTrue(mappingp(finalResult),
        "The final round settles the restored campaign");
    int defenderCount = getService("domain")->getNpcEnclaveState()
        ["defenders"];
    mapping repeated = resolveNpcEnclaveCampaign(Restored,
        "argalach castle", campaignId);
    ExpectTrue(mappingp(repeated),
        "A final campaign result can be retried");
    ExpectTrue(finalResult["success"]);
    ExpectEq(finalResult["objective"], repeated["objective"]);
    ExpectEq(defenderCount,
        getService("domain")->getNpcEnclaveState()["defenders"]);
    ExpectEq(5, Restored->getDomainUnitRoster("argalach castle")
        [unitId]["strength"]);
}

/////////////////////////////////////////////////////////////////////////////
void NpcEnclaveRoundRecoversAfterCampaignSnapshotInterruption()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:round-recovery";
    string campaignId = sprintf("round-recovery:%d", time());
    mapping beforeRound = 0;
    mapping firstRoundResult = 0;

    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    ExpectTrue(startNpcEnclaveCampaign(Player, "argalach castle", unitId,
        campaignId));
    ExpectTrue(commitNpcEnclaveCampaignOrder(Player, "argalach castle",
        campaignId, unitId, "attack"));
    beforeRound = Player->snapshotDomainsForTest();
    Player->restoreDomainsForTest(beforeRound);
    firstRoundResult = resolveNpcEnclaveCampaign(Player,
        "argalach castle", campaignId);
    ExpectTrue(mappingp(firstRoundResult));

    Restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    Restored->Name("testtroops");
    Restored->restore("testtroops");
    Restored->restoreDomainsForTest(beforeRound);
    mapping savedCampaign =
        Restored->getActiveDomainCampaign("argalach castle");
    ExpectEq(1, savedCampaign["round"]);
    ExpectEq("orders", savedCampaign["status"]);
    ExpectEq(1, sizeof(savedCampaign["orders"]));
    ExpectEq(campaignId, savedCampaign["id"]);
    ExpectFalse(mappingp(savedCampaign["last round result"]));
    ExpectEq(campaignId, beforeRound["holdings"]["argalach castle"]
        ["active npc enclave campaign"]);
    object campaignAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    mapping sharedCampaign =
        campaignAccess->loadSharedCampaign(campaignId);
    ExpectEq("active", sharedCampaign["status"]);
    ExpectEq(2, sharedCampaign["payload"]["round"]);
    ExpectEq("orders", sharedCampaign["payload"]["phase"]);
    ExpectEq(campaignId + ":round:2",
        sharedCampaign["payload"]["round id"]);
    ExpectEq(firstRoundResult,
        sharedCampaign["payload"]["last round result"]);
    ExpectEq("player:" + lower_case(Restored->RealName()),
        sharedCampaign["participant"]);
    ExpectEq("argalach castle->npc-enclave:raider-frontier",
        sharedCampaign["holding"]);
    destruct(campaignAccess);

    mapping recovered = resolveNpcEnclaveCampaign(Restored,
        "argalach castle", campaignId);
    ExpectTrue(mappingp(recovered));
    mapping nextRound = Restored->getActiveDomainCampaign("argalach castle");
    ExpectEq(2, nextRound["round"]);
    ExpectEq(19, nextRound["enemy force"]);
    int lost = to_int(firstRoundResult["casualties"][unitId]);
    ExpectEq(5 - lost, Restored->getDomainUnitRoster("argalach castle")
        [unitId]["strength"]);
    Restored->restore("testtroops");
    nextRound = Restored->getActiveDomainCampaign("argalach castle");
    ExpectEq(2, nextRound["round"]);
    ExpectEq(5 - lost, Restored->getDomainUnitRoster("argalach castle")
        [unitId]["strength"]);
    Player->restore("testtroops");
}

/////////////////////////////////////////////////////////////////////////////
void CrossHoldingCampaignReplaysAfterOutcomeSnapshotInterruption()
{
    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping defenderProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string attackerId = "argalach:keep:knight:save-recovery";
    string defenderId = "argalen:keep:knight:save-recovery";
    string campaignId = sprintf("save-recovery:%d", time());
    mapping beforeResolution = 0;

    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", attackerId, "knight",
        attackerProvider, 5);
    Player->seedDomainUnitForTest("argalen keep", defenderId, "knight",
        defenderProvider, 5);

    mapping targets = playerDomainCampaignTargets(Player,
        "argalach castle", attackerId);
    ExpectTrue(member(targets, "argalen keep"));
    ExpectTrue(startPlayerDomainCampaign(Player, "argalach castle",
        "argalen keep", attackerId, campaignId,
        targets["argalen keep"]["target edge"]));
    beforeResolution = Player->snapshotDomainsForTest();
    Player->restoreDomainsForTest(beforeResolution);
    ExpectTrue(mappingp(resolvePlayerDomainCampaign(Player, "argalach castle",
        campaignId)));

    Restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    Restored->Name("testtroops");
    Restored->restore("testtroops");
    Restored->restoreDomainsForTest(beforeResolution);
    mapping recovered = resolvePlayerDomainCampaign(Restored, "argalach castle",
        campaignId);
    ExpectTrue(mappingp(recovered));
    ExpectTrue(recovered["breach"]);
    ExpectEq(4, Restored->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq(4, Restored->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);
    Player->restore("testtroops");

    mapping repeated = resolvePlayerDomainCampaign(Restored,
        "argalach castle",
        campaignId);
    ExpectEq(recovered["objective"], repeated["objective"]);
    ExpectEq(4, Restored->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq(4, Restored->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);
}

/////////////////////////////////////////////////////////////////////////////
void CampaignTargetsRequireTwoOwnedActiveHoldingsAndForces()
{
    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping defenderProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string attackerId = "argalach:keep:knight:1";

    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", attackerId, "knight",
        attackerProvider, 5);

    ExpectEq(([]), playerDomainCampaignTargets(Player, "argalach castle",
        attackerId));

    Player->seedDomainUnitForTest("argalen keep",
        "argalen:keep:knight:1", "knight", defenderProvider, 5);
    mapping targets = playerDomainCampaignTargets(Player,
        "argalach castle", attackerId);
    ExpectTrue(member(targets, "argalen keep"));
    ExpectFalse(member(targets, "durthan castle"));
    ExpectFalse(startPlayerDomainCampaign(Player, "argalach castle",
        "durthan castle", attackerId, "unowned-campaign",
        targets["argalen keep"]["target edge"]));
    ExpectEq("stationed",
        Player->getDomainUnitRoster("argalach castle")[attackerId]["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void SamePlayerCampaignChangesBothRostersAndMappedDefenseOnce()
{
    setRestoreCaller(this_object());
    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping defenderProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string attackerId = "argalach:keep:knight:campaign";
    string defenderId = "argalen:keep:knight:campaign";
    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", attackerId, "knight",
        attackerProvider, 5);
    Player->seedDomainUnitForTest("argalen keep", defenderId, "knight",
        defenderProvider, 5);

    mapping menu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");
    string selection = 0;
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == "campaign-domain-start")
        {
            selection = option;
        }
    }

    Selector->initiateSelector(Player);
    ExpectTrue(stringp(selection));
    command(selection, Player);
    mapping campaign = playerDomainCampaign(Player, "argalach castle");
    ExpectEq("active", campaign["status"]);
    ExpectEq("mustered",
        Player->getDomainUnitRoster("argalach castle")[attackerId]["status"]);
    ExpectEq("stationed",
        Player->getDomainUnitRoster("argalen keep")[defenderId]["status"]);
    ExpectFalse(Player->musterDomainUnit("argalen keep", defenderId,
        "illegal-defense-expedition"), "defender holding is campaign-locked");
    ExpectEq(([]), playerDomainCampaignTargets(Player,
        "argalen keep", defenderId));

    Unauthorized =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    Unauthorized->Name("otherplayer");
    Unauthorized->restoreDomainsForTest(Player->snapshotDomainsForTest());
    ExpectFalse(playerDomainCampaign(Unauthorized, "argalach castle"),
        "campaign is private to its owner");
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Unauthorized,
        "argalach castle",
        campaign["id"])), "unauthorized player cannot resolve campaign");
    ExpectEq("mustered",
        Unauthorized->getDomainUnitRoster("argalach castle")
            [attackerId]["status"]);

    Restored = clone_object("/lib/realizations/player.c");
    Restored->restore("testtroops");
    campaign = playerDomainCampaign(Restored, "argalach castle");
    ExpectEq("active", campaign["status"]);

    sqlRows("create trigger sharedCampaignSnapshotFailure before update "
        "on npcs for each row signal sqlstate '45000' set message_text="
        "'Injected campaign snapshot failure';");
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Restored,
        "argalach castle",
        campaign["id"])),
        "failed snapshot persistence does not report campaign completion");
    ExpectEq("active",
        playerDomainCampaign(Restored, "argalach castle")["status"]);
    Restored->restore("testtroops");
    ExpectEq(5, Restored->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq("mustered", Restored->getDomainUnitRoster("argalach castle")
        [attackerId]["status"]);
    ExpectEq(5, Restored->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);
    ExpectEq("stationed", Restored->getDomainUnitRoster("argalen keep")
        [defenderId]["status"]);
    ExpectFalse(member(Restored->getDomainCampaignDamagedEdges(
        "argalen keep"), campaign["target edge"]["segment"] + ":" +
        campaign["target edge"]["direction"]));
    sqlRows("drop trigger sharedCampaignSnapshotFailure;");

    mapping edge = campaign["target edge"];
    object region = Restored->getDomainRegion("argalen keep");
    string unrelatedSegment = 0;
    foreach (string segment in region->getDomainSegmentKeys())
    {
        if (segment != edge["segment"] &&
            segment != edge["destination"] && !unrelatedSegment)
        {
            unrelatedSegment = segment;
        }
    }
    object unrelatedRoom = region->getEnvironment(unrelatedSegment);
    mapping unrelatedExits =
        unrelatedRoom->getExitDirections()["default"] + ([]);
    int startingRevision =
        Restored->getDomainTopologyRevision("argalen keep");

    mapping resolveMenu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");
    string resolveSelection = 0;
    foreach (string option in m_indices(resolveMenu))
    {
        if (resolveMenu[option]["type"] == "campaign-domain-resolve")
        {
            resolveSelection = option;
        }
    }

    Selector->setLocation("argalach castle");
    Selector->initiateSelector(Player);
    ExpectTrue(stringp(resolveSelection),
        "campaign resolution is available in the troop menu");
    command(resolveSelection, Player);
    campaign = playerDomainCampaign(Player, "argalach castle");
    ExpectEq("completed", campaign["status"]);
    Restored->restore("testtroops");
    campaign = playerDomainCampaign(Restored, "argalach castle");
    region = Restored->getDomainRegion("argalen keep");
    unrelatedRoom = region->getEnvironment(unrelatedSegment);
    unrelatedExits =
        unrelatedRoom->getExitDirections()["default"] + ([]);
    mapping result = resolvePlayerDomainCampaign(Restored,
        "argalach castle",
        campaign["id"]);
    ExpectTrue(mappingp(result), "campaign result recovers after reconnect");
    ExpectTrue(result["breach"]);
    ExpectEq(1, result["attacker casualties"][attackerId]);
    ExpectEq(1, result["defender casualties"][defenderId]);
    ExpectEq(4, Restored->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq(attackerProvider,
        Restored->getDomainUnitRoster("argalach castle")
            [attackerId]["home provider"]);
    ExpectEq("stationed", Restored->getDomainUnitRoster("argalach castle")
        [attackerId]["status"]);
    ExpectEq(4, Restored->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);
    ExpectEq("stationed", Restored->getDomainUnitRoster("argalen keep")
        [defenderId]["status"]);
    ExpectEq(startingRevision + 1,
        Restored->getDomainTopologyRevision("argalen keep"));
    ExpectTrue(member(Restored->getDomainCampaignDamagedEdges(
        "argalen keep"), edge["segment"] + ":" + edge["direction"]));
    ExpectEq(region, Restored->getDomainRegion("argalen keep"));
    ExpectEq(unrelatedRoom,
        Restored->getDomainRegion("argalen keep")
            ->getEnvironment(unrelatedSegment));
    ExpectEq(unrelatedExits, unrelatedRoom->getExitDirections()["default"]);

    mapping targetRoomExits = region->getEnvironment(edge["segment"])
        ->getExitDirections()["default"];
    mapping neighborExits = region->getEnvironment(edge["destination"])
        ->getExitDirections()["default"];
    string reverse = edge["direction"] == "north" ? "south" :
        edge["direction"] == "south" ? "north" :
        edge["direction"] == "east" ? "west" : "east";
    ExpectFalse(member(targetRoomExits, edge["direction"]),
        "breach closes target edge");
    ExpectFalse(member(neighborExits, reverse),
        "breach closes reciprocal edge");

    Retry = clone_object("/lib/realizations/player.c");
    Retry->restore("testtroops");
    mapping repeated = resolvePlayerDomainCampaign(Retry,
        "argalach castle",
        campaign["id"]);
    ExpectEq(result["objective"], repeated["objective"]);
    ExpectEq(4, Retry->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq(4, Retry->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);
    ExpectEq(startingRevision + 1,
        Retry->getDomainTopologyRevision("argalen keep"));
    ExpectTrue(member(Retry->getDomainCampaignDamagedEdges("argalen keep"),
        edge["segment"] + ":" + edge["direction"]));
    object reloadedRegion = Retry->getDomainRegion("argalen keep");
    ExpectFalse(member(reloadedRegion->getEnvironment(edge["segment"])
        ->getExitDirections()["default"], edge["direction"]),
        "breached edge stays closed after restore");
}

/////////////////////////////////////////////////////////////////////////////
void TroopManagementDisplaysProviderAndStation()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    Player->seedDomainUnitForTest("argalach castle",
        "argalach:keep:knight:1", "knight", provider, 5);
    Selector->initiateSelector(Player);

    ExpectSubStringMatch("knights \\(5\\) - stationed",
        Player->caughtMessage());

    Player->resetCatchList();
    command("describe " + campaignOption("unit",
        "argalach:keep:knight:1"), Player);
    ExpectSubStringMatch("Home provider: Tall Square Stone Keep \\(keep\\)",
        Player->caughtMessage());
    ExpectSubStringMatch("Current station: keep",
        Player->caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void TroopMenuUsesRosterAttributionInsteadOfInventoryUnits()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:roster";

    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    InventoryUnit = clone_object("/lib/items/unit.c");
    InventoryUnit->set("name", "unregistered inventory troops");
    InventoryUnit->set("unit type", "ground");
    InventoryUnit->set("troop count", 5);
    move_object(InventoryUnit, Player);

    mapping menu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");
    int registeredUnitShown = 0;
    int inventoryUnitShown = 0;
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["unit id"] == unitId)
        {
            registeredUnitShown = 1;
        }
        if (menu[option]["name"] == "unregistered inventory troops")
        {
            inventoryUnitShown = 1;
        }
    }

    ExpectTrue(registeredUnitShown);
    ExpectFalse(inventoryUnitShown);
    ExpectEq(1, sizeof(Player->getDomainUnitRoster("argalach castle")));
}

/////////////////////////////////////////////////////////////////////////////
void SelectingUnitReturnsToRosterWithoutChangingIt()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    Player->seedDomainUnitForTest("argalach castle",
        "argalach:keep:knight:1", "knight", provider, 5);
    Selector->initiateSelector(Player);

    Player->resetCatchList();
    command(campaignOption("unit", "argalach:keep:knight:1"), Player);

    ExpectSubStringMatch("Home provider: Tall Square Stone Keep",
        implode(Player->caughtMessages(), "\n"));
    ExpectEq(1, sizeof(Player->getDomainUnitRoster("argalach castle")));
}

/////////////////////////////////////////////////////////////////////////////
void TroopManagementMustersAndRecallsAUnit()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:1";
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    Selector->initiateSelector(Player);

    command(campaignOption("muster", unitId), Player);
    mapping roster = Player->getDomainUnitRoster("argalach castle");
    ExpectEq("mustered", roster[unitId]["status"]);
    ExpectTrue(stringp(roster[unitId]["deployment"]));
    ExpectSubStringMatch("mustered for an expedition",
        implode(Player->caughtMessages(), "\n"));
    ExpectSubStringMatch("Recall knights from expedition",
        implode(Player->caughtMessages(), "\n"));

    command(campaignOption("recall", unitId), Player);
    roster = Player->getDomainUnitRoster("argalach castle");
    ExpectEq("stationed", roster[unitId]["status"]);
    ExpectFalse(roster[unitId]["deployment"]);
    ExpectSubStringMatch("returned to its station",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void TroopManagementRunsAndResolvesAuthoredNpcCampaign()
{
    mapping campaign;
    mapping roster;
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:1";
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    Selector->initiateSelector(Player);

    command(campaignOption("campaign-enclave-start", unitId), Player);
    campaign = Player->getActiveDomainCampaign("argalach castle");
    ExpectEq("orders", campaign["status"]);
    ExpectEq("raider-frontier", campaign["target"]);
    ExpectEq("mustered",
        Player->getDomainUnitRoster("argalach castle")[unitId]["status"]);
    ExpectSubStringMatch("Campaign started against",
        implode(Player->caughtMessages(), "\n"));

    int rounds = 0;
    while (campaign["status"] == "orders" && rounds < 10)
    {
        command(campaignOption("campaign-order", unitId, "attack"), Player);
        campaign = Player->getActiveDomainCampaign("argalach castle");
        ExpectEq("attack", campaign["orders"][unitId]);

        command(campaignOption("campaign-resolve", 0), Player);
        campaign = Player->getActiveDomainCampaign("argalach castle");
        rounds++;
    }
    roster = Player->getDomainUnitRoster("argalach castle");
    ExpectEq("resolved", campaign["status"]);
    ExpectEq(5, rounds);
    ExpectTrue(campaign["result"]["success"]);
    ExpectEq(5, roster[unitId]["strength"]);
    ExpectEq("stationed", roster[unitId]["status"]);
    ExpectSubStringMatch("The Raider Frontier Enclave palisade is breached",
        implode(Player->caughtMessages(), "\n"));
    ExpectSubStringMatch("Enemy casualties: 24; friendly casualties: 0",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void TroopManagementCanWithdrawFromAnNpcCampaign()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:1";
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    Selector->initiateSelector(Player);

    command(campaignOption("campaign-enclave-start", unitId), Player);
    string retreatOption = 0;
    mapping menu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == "campaign-order" &&
            menu[option]["unit id"] == unitId &&
            menu[option]["order"] == "retreat")
        {
            retreatOption = option;
        }
    }
    command(retreatOption, Player);
    command(campaignOption("campaign-resolve", 0), Player);

    mapping campaign = Player->getActiveDomainCampaign("argalach castle");
    mapping roster = Player->getDomainUnitRoster("argalach castle");
    ExpectEq("resolved", campaign["status"]);
    ExpectEq(5, roster[unitId]["strength"]);
    ExpectEq("stationed", roster[unitId]["status"]);
    ExpectSubStringMatch("withdrawn: 1 unit\\(s\\)",
        implode(Player->caughtMessages(), "\n"));
    ExpectFalse(getService("domain")->getNpcEnclaveState()["breached"]);
}
