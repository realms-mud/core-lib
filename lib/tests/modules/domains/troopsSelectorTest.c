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
object Opponent;
object OpponentSelector;
object InventoryUnit;
object *BonusCampaignOwners;

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyCampaignTestValue(mixed value)
{
    mixed ret = value;
    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key in m_indices(value))
        {
            ret[key] = copyCampaignTestValue(value[key]);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyCampaignTestValue(value[index]);
        }
    }
    return ret;
}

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
private mapping exitDestinations(mapping exits)
{
    mapping ret = ([]);
    if (mappingp(exits))
    {
        foreach (string direction, mixed exit in exits)
        {
            ret[direction] = mappingp(exit) &&
                member(exit, "destination") ?
                exit["destination"] : exit;
        }
    }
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
private int commitPlayerDomainCampaignOrder(object player,
    string attackerLocation, string campaignId, string order)
{
    int ret = getService("domain")->commitPlayerDomainCampaignOrder(player,
        playerHoldingsForCampaign(player), attackerLocation, campaignId,
        order);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
private int commitPlayerDomainCampaignDefenseOrder(object player,
    string defenderLocation, string campaignId, string order)
{
    int ret = getService("domain")->
        commitPlayerDomainCampaignDefenseOrder(player,
            playerHoldingsForCampaign(player), defenderLocation, campaignId,
            order);
    return ret;
}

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
private mapping resolveOwnerBonusCampaign(object owner, string trait,
    string attackerTroopType, string defenderTroopType)
{
    mapping ret = ([]);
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
    string attackerId = "owner-bonus-attacker";
    string defenderId = "owner-bonus-defender";
    string campaignId = sprintf("owner-bonus:%s", owner->RealName());

    owner->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    owner->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c");
    if (stringp(trait))
    {
        owner->addTrait(trait);
    }
    owner->addPlayerHolding("argalach castle");
    owner->addPlayerHolding("argalen keep");
    owner->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    owner->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    owner->seedDomainUnitForTest("argalach castle", attackerId,
        attackerTroopType, attackerProvider, 3);
    owner->seedDomainUnitForTest("argalen keep", defenderId,
        defenderTroopType, defenderProvider, 5);

    mapping targets = playerDomainCampaignTargets(owner, "argalach castle",
        attackerId);
    mapping target = mappingp(targets["argalen keep"]) ?
        targets["argalen keep"] : 0;

    if (mappingp(target) &&
        startPlayerDomainCampaign(owner, "argalach castle",
            "argalen keep", attackerId, campaignId,
            target["target edge"]) &&
        commitPlayerDomainCampaignOrder(owner, "argalach castle",
            campaignId, "assault") &&
        commitPlayerDomainCampaignDefenseOrder(owner, "argalen keep",
            campaignId, "hold"))
    {
        if (stringp(trait))
        {
            owner->removeTrait(trait);
        }
        mapping result = resolvePlayerDomainCampaign(owner,
            "argalach castle", campaignId);
        if (mappingp(result))
        {
            mapping replay = getService("domain")->
                resolvePlayerDomainCampaign(owner,
                    playerHoldingsForCampaign(owner), "argalach castle",
                    campaignId, result["round id"]);
            ret = ([
                "result": result,
                "replay": replay,
                "campaign": playerDomainCampaign(owner, "argalach castle")
            ]);
        }
    }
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
private void createTestPlayerAccount(string name)
{
    object authentication = clone_object(
        "/lib/modules/secure/dataServices/authenticationDataService.c");
    authentication->saveUser(name, name, "127.0.0.1");
    destruct(authentication);
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    mapping playerData = Database->Gorthaur();
    playerData["name"] = name;
    playerData["userName"] = name;
    dataAccess->savePlayerData(playerData);
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "sqlRows", "createTestPlayerAccount",
        "copyCampaignTestValue", "campaignOption",
        "playerHoldingsForCampaign",
        "playerNpcEnclaveCampaignTarget", "playerDomainCampaignTargets",
        "exitDestinations", "startNpcCampaign",
        "resolveNpcEnclaveCampaign",
        "startNpcEnclaveCampaign", "commitNpcEnclaveCampaignOrder",
        "startPlayerDomainCampaign", "commitPlayerDomainCampaignOrder",
        "commitPlayerDomainCampaignDefenseOrder",
        "playerDomainCampaign",
        "resolvePlayerDomainCampaign", "resolveOwnerBonusCampaign" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    InventoryUnit = 0;
    BonusCampaignOwners = ({});
    setRestoreCaller(this_object());
    Database =
        clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    validateTestDatabase();
    createTestPlayerAccount("testtroops");
    getService("domain")->resetNpcEnclaveForTesting();
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("testtroops");
    Player->Race("human");
    Player->addCommands();
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c");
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
    if (objectp(OpponentSelector))
    {
        destruct(OpponentSelector);
    }
    if (objectp(Opponent))
    {
        destruct(Opponent);
    }
    if (objectp(InventoryUnit))
    {
        destruct(InventoryUnit);
    }
    foreach (object owner in BonusCampaignOwners)
    {
        if (objectp(owner))
        {
            destruct(owner);
        }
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
private nomask varargs void completeUnitStation(string location,
    string section,
    string blueprint)
{
    Player->seedDomainCampaignProviderForTest(location, section, blueprint);
    mapping project = Player->getDomainHoldingsForService()[location]
        ["upgrades"][section];
    project["construction completion"] = time() - 1;
    project["condition"] = 100;
}

/////////////////////////////////////////////////////////////////////////////
private nomask varargs string stationOption(string unitId, string section)
{
    string ret = 0;
    mapping menu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");

    foreach (string option in m_indices(menu))
    {
        mapping station = menu[option]["station"];
        if (menu[option]["type"] == "station-unit" &&
            menu[option]["unit id"] == unitId &&
            mappingp(station) && station["section"] == section)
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
    ExpectTrue(sizeof(targets["argalen keep"]["target edges"]) > 1,
        "holdings without station anchors keep legacy edge targeting");
    ExpectTrue(startPlayerDomainCampaign(Player, "argalach castle",
        "argalen keep", attackerId, campaignId,
        targets["argalen keep"]["target edge"]));
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Player,
        "argalach castle", campaignId)),
        "campaign resolution requires a committed order");
    ExpectFalse(commitPlayerDomainCampaignOrder(Player, "argalach castle",
        campaignId, "invalid"), "unsupported orders are rejected");
    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalach castle",
        campaignId, "assault"));
    ExpectFalse(commitPlayerDomainCampaignOrder(Player, "argalach castle",
        campaignId, "withdraw"), "the committed order cannot be replaced");
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Player,
        "argalach castle", campaignId)),
        "an assault waits for defender readiness");
    ExpectTrue(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalen keep", campaignId, "hold"));
    ExpectFalse(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalen keep", campaignId, "hold"),
        "defender readiness cannot be recommitted");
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
void FailedPlayerCampaignPersistsNextRoundAndReplaysRoundResults()
{
    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping defenderProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string attackerId = "argalen:keep:knight:rounds";
    string defenderId = "argalach:keep:knight:rounds";
    string campaignId = sprintf("rounds:%d", time());

    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalen keep", attackerId, "knight",
        attackerProvider, 3);
    Player->seedDomainUnitForTest("argalach castle", defenderId, "knight",
        defenderProvider, 5);

    mapping targets = playerDomainCampaignTargets(Player,
        "argalen keep", attackerId);
    mapping target = mappingp(targets["argalach castle"]) ?
        targets["argalach castle"] : 0;
    if (!mappingp(target))
    {
        raise_error("Expected a campaign target at Argalach Castle.\n");
    }
    mapping edge = 0;
    foreach (mapping candidate in target["target edges"])
    {
        if (candidate["edge action"] == "breach")
        {
            edge = candidate;
        }
    }
    ExpectTrue(mappingp(edge));
    ExpectTrue(startPlayerDomainCampaign(Player, "argalen keep",
        "argalach castle", attackerId, campaignId, edge));
    string firstRoundId = campaignId + ":round:1";
    int topologyRevision =
        Player->getDomainTopologyRevision("argalach castle");
    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalen keep",
        campaignId, "assault"));
    ExpectTrue(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalach castle", campaignId, "hold"));

    sqlRows("create trigger sharedCampaignSnapshotFailure before update "
        "on npcs for each row signal sqlstate '45000' set message_text="
        "'Injected campaign snapshot failure';");
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Player,
        "argalen keep", campaignId)),
        "failed round snapshot leaves the first round retryable");
    ExpectEq(3, Player->getDomainUnitRoster("argalen keep")
        [attackerId]["strength"]);
    ExpectEq(5, Player->getDomainUnitRoster("argalach castle")
        [defenderId]["strength"]);
    mapping failedCampaign = playerDomainCampaign(Player, "argalen keep");
    ExpectEq("active", failedCampaign["status"]);
    ExpectEq(1, failedCampaign["round"]);
    sqlRows("drop trigger sharedCampaignSnapshotFailure;");

    mapping firstResult = resolvePlayerDomainCampaign(Player,
        "argalen keep", campaignId);
    ExpectTrue(mappingp(firstResult));
    ExpectFalse(firstResult["breach"]);
    ExpectFalse(firstResult["campaign complete"]);
    ExpectEq(firstRoundId, firstResult["round id"]);
    ExpectEq(1, Player->getDomainUnitRoster("argalen keep")
        [attackerId]["strength"]);
    ExpectEq(4, Player->getDomainUnitRoster("argalach castle")
        [defenderId]["strength"]);
    ExpectEq(topologyRevision,
        Player->getDomainTopologyRevision("argalach castle"));
    ExpectFalse(member(Player->getDomainCampaignDamagedEdges(
        "argalach castle"), edge["segment"] + ":" + edge["direction"]));

    Restored = clone_object("/lib/realizations/player.c");
    Restored->restore("testtroops");
    mapping campaign = playerDomainCampaign(Restored, "argalen keep");
    string secondRoundId = campaignId + ":round:2";
    ExpectEq("active", campaign["status"]);
    ExpectEq(2, campaign["round"]);
    ExpectEq(secondRoundId, campaign["round id"]);
    ExpectEq(1, campaign["attacker unit"]["strength"]);
    ExpectEq(4, campaign["defender unit"]["strength"]);
    ExpectEq(firstRoundId,
        campaign["round results"][firstRoundId]["round id"]);
    ExpectFalse(member(campaign, "order"));
    ExpectFalse(member(campaign, "defender order"));

    mapping repeated = getService("domain")->resolvePlayerDomainCampaign(
        Restored, Restored->getDomainHoldingsForService(),
        "argalen keep", campaignId, firstRoundId);
    ExpectEq(firstResult["objective"], repeated["objective"]);
    ExpectEq(1, Restored->getDomainUnitRoster("argalen keep")
        [attackerId]["strength"]);
    ExpectEq(4, Restored->getDomainUnitRoster("argalach castle")
        [defenderId]["strength"]);
    ExpectEq(topologyRevision,
        Restored->getDomainTopologyRevision("argalach castle"));

    ExpectTrue(getService("domain")->commitPlayerDomainCampaignOrder(
        Restored, Restored->getDomainHoldingsForService(),
        "argalen keep", campaignId, "assault", secondRoundId));
    ExpectFalse(mappingp(getService("domain")->
        resolvePlayerDomainCampaign(Restored,
            Restored->getDomainHoldingsForService(), "argalen keep",
            campaignId, secondRoundId)),
        "each assault round waits for a new defender hold");
    mapping defenseMenu = getService("domain")->getTroopsMenu(Restored,
        "argalach castle");
    string defenseSelection = 0;
    foreach (string option in m_indices(defenseMenu))
    {
        if (defenseMenu[option]["type"] ==
            "campaign-domain-defense-order")
        {
            defenseSelection = option;
        }
    }
    ExpectTrue(stringp(defenseSelection));
    ExpectEq(secondRoundId, defenseMenu[defenseSelection]["round id"]);
    ExpectTrue(getService("domain")->commitPlayerDomainCampaignDefenseOrder(
        Restored, Restored->getDomainHoldingsForService(), "argalach castle",
        campaignId, "hold", secondRoundId));
    mapping finalResult = getService("domain")->resolvePlayerDomainCampaign(
        Restored, Restored->getDomainHoldingsForService(),
        "argalen keep", campaignId, secondRoundId);
    ExpectTrue(mappingp(finalResult));
    ExpectTrue(finalResult["campaign complete"]);
    ExpectEq("completed",
        playerDomainCampaign(Restored, "argalen keep")["status"]);
    ExpectEq("destroyed", Restored->getDomainUnitRoster("argalen keep")
        [attackerId]["status"]);

    mapping repeatedFinal = getService("domain")->
        resolvePlayerDomainCampaign(Restored,
            Restored->getDomainHoldingsForService(), "argalen keep",
            campaignId, secondRoundId);
    ExpectEq(finalResult["objective"], repeatedFinal["objective"]);
    repeated = getService("domain")->resolvePlayerDomainCampaign(Restored,
        Restored->getDomainHoldingsForService(), "argalen keep",
        campaignId, firstRoundId);
    ExpectEq(firstResult["objective"], repeated["objective"]);
    ExpectEq(0, Restored->getDomainUnitRoster("argalen keep")
        [attackerId]["strength"]);
    ExpectEq(3, Restored->getDomainUnitRoster("argalach castle")
        [defenderId]["strength"]);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerDomainCampaignCanWithdrawWithoutCasualtiesOrMapChanges()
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
    string attackerId = "argalach:keep:knight:withdraw";
    string defenderId = "argalen:keep:knight:withdraw";
    string campaignId = sprintf("withdraw:%d", time());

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
    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalach castle",
        campaignId, "withdraw"));

    mapping result = resolvePlayerDomainCampaign(Player, "argalach castle",
        campaignId);
    ExpectTrue(mappingp(result));
    ExpectEq("withdraw", result["order"]);
    ExpectFalse(result["breach"]);
    ExpectEq(0, result["attacker casualties"][attackerId]);
    ExpectEq(0, result["defender casualties"][defenderId]);
    ExpectTrue(result["campaign complete"]);
    ExpectEq("completed",
        playerDomainCampaign(Player, "argalach castle")["status"]);
    ExpectEq(5, Player->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq("stationed",
        Player->getDomainUnitRoster("argalach castle")[attackerId]["status"]);
    ExpectEq(5, Player->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);
    ExpectFalse(sizeof(Player->getDomainCampaignDamagedEdges(
        "argalen keep")));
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
void BasicTroopsResearchIsRequiredAtCampaignCommit()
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
    string attackerId = "argalach:keep:knight:research-gate";
    string researchTree =
        "/lib/instances/research/domains/domainStewardship.c";
    string troopResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    object commander = Player->addHenchman("argalach castle", ([
        "name": "Research Gate Commander",
        "type": "soldier",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));

    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", attackerId, "knight",
        attackerProvider, 5);
    Player->seedDomainUnitForTest("argalen keep",
        "argalen:keep:knight:research-gate", "knight", defenderProvider, 5);

    mapping targets = playerDomainCampaignTargets(Player,
        "argalach castle", attackerId);
    mapping target = targets["argalen keep"];
    ExpectTrue(mappingp(target));

    Player->removeResearchBySource("domains");
    object domainService = getService("domain");
    ExpectFalse(domainService->canAssignDomainUnitCommanderForPlayer(Player,
        "argalach castle", attackerId, commander->rosterId()));
    ExpectFalse(domainService->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", attackerId, commander->rosterId()));
    ExpectEq(([]), playerDomainCampaignTargets(Player, "argalach castle",
        attackerId));
    ExpectFalse(startPlayerDomainCampaign(Player, "argalach castle",
        "argalen keep", attackerId, "locked-domain-campaign",
        target["target edge"]));

    ExpectTrue(Player->addResearchTree(researchTree));
    ExpectTrue(Player->initiateResearch(troopResearch));
    mapping unlockedTargets = playerDomainCampaignTargets(Player,
        "argalach castle", attackerId);
    ExpectTrue(member(unlockedTargets, "argalen keep"));
    ExpectTrue(startPlayerDomainCampaign(Player, "argalach castle",
        "argalen keep", attackerId, "unlocked-domain-campaign",
        unlockedTargets["argalen keep"]["target edge"]));
}

/////////////////////////////////////////////////////////////////////////////
void ArgalachCampaignMapIsAuthoredAndReachedFromItsHarbor()
{
    object service = getService("domain");
    mapping holding = service->getPlayerHolding(Player, "argalach castle");
    object authoredRegion =
        load_object("/areas/argalach-castle/grounds/region.c");
    object argalenRegion =
        load_object("/areas/argalen-keep/keep-interior/region.c");
    mapping entryCell = authoredRegion->coordinateToMapping(0, 2);
    object port = load_object(
        "/lib/modules/domains/trading/ports/argalach-castle.c");
    mapping portExits = port->getExitDirections()["default"];
    mapping projection = Player->getDomainProjectionEntry(
        "/areas/argalach-castle/grounds/0x2.c");
    object domainRegion = mappingp(projection) ?
        projection["region"] : 0;
    string *segments = objectp(domainRegion) ?
        domainRegion->getDomainSegmentKeys() : ({});
    mapping roomIdentities = ([]);
    mapping visited = ([]);
    string *pending = ({ "0x2" });
    int argalenRoomCount = 0;

    for (int x = 0; x < argalenRegion->xDimension(); x++)
    {
        for (int y = 0; y < argalenRegion->yDimension(); y++)
        {
            mapping cell = argalenRegion->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                argalenRoomCount++;
            }
        }
    }

    ExpectEq("/lib/modules/domains/trading/ports/argalach-castle.c",
        holding["entry point"]);
    ExpectEq("/areas/argalach-castle/grounds/region.c",
        holding["authored region"]);
    ExpectEq("0x2", holding["entry coordinate"]);
    ExpectEq("entry", entryCell["room type"]);
    ExpectEq("/areas/argalach-castle/grounds/0x2.c",
        program_name(entryCell["environment"]));
    ExpectEq("/areas/argalen-keep/patrol-coast/10x5.c",
        portExits["east"]);
    ExpectEq("/areas/argalach-castle/grounds/0x2.c",
        portExits["west"]);
    ExpectTrue(mappingp(projection));
    ExpectEq("0x2", projection["destination"]);
    ExpectEq(7, sizeof(segments));
    ExpectTrue(domainRegion->isDomainSegment("0x2"));
    ExpectEq("/areas/argalach-castle/grounds/0x2.c",
        program_name(domainRegion->getEnvironment("0x2")));
    mapping *breachableEdges =
        domainRegion->getCampaignBreachableEdges();
    ExpectEq(1, sizeof(breachableEdges));
    ExpectEq("2x0", breachableEdges[0]["segment"]);
    ExpectEq("north", breachableEdges[0]["direction"]);
    ExpectFalse(member(domainRegion->getEnvironment("2x0")
        ->getExitDirections()["default"], "north"),
        "the authored campaign gate starts closed");
    ExpectEq(29, argalenRoomCount);
    ExpectEq("0x2",
        holding["fixed emplacement segment anchors"]
            ["northwest castle tower"]);

    foreach (string segment in segments)
    {
        object room = domainRegion->getEnvironment(segment);
        if (objectp(room))
        {
            string roomPath = program_name(room);
            ExpectFalse(member(roomIdentities, roomPath));
            roomIdentities[roomPath] = 1;
        }
    }
    ExpectEq(7, sizeof(roomIdentities));

    while (sizeof(pending))
    {
        string segment = pending[0];
        pending = sizeof(pending) > 1 ? pending[1..] : ({});
        if (!member(visited, segment))
        {
            visited[segment] = 1;
            object room = domainRegion->getEnvironment(segment);
            mapping exits = room->getExitDirections()["default"];
            foreach (string direction, mixed exit in exits)
            {
                if (mappingp(exit) && exit["region"] == domainRegion &&
                    !member(visited, exit["destination"]))
                {
                    pending += ({ exit["destination"] });
                }
            }
        }
    }
    ExpectEq(7, sizeof(visited));
}

/////////////////////////////////////////////////////////////////////////////
void CampaignBreachOpensOnlyTheAuthoredGateAndSurvivesRestore()
{
    Player->addPlayerHolding("argalen keep");
    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping defenderProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string attackerId = "argalen:knight:gate-breach";
    string defenderId = "argalach:knight:gate-breach";
    string campaignId = sprintf("gate-breach:%d", time());

    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalen keep", attackerId, "knight",
        attackerProvider, 5);
    Player->seedDomainUnitForTest("argalach castle", defenderId, "knight",
        defenderProvider, 1);

    mapping targets = playerDomainCampaignTargets(Player, "argalen keep",
        attackerId);
    mapping target = targets["argalach castle"];
    mapping gate = 0;
    if (!mappingp(target))
    {
        raise_error(sprintf("Argalach was not a campaign target: %O",
            targets));
    }
    foreach (mapping edge in target["target edges"])
    {
        if (edge["segment"] == "2x0" && edge["direction"] == "north")
        {
            gate = edge;
        }
    }
    ExpectTrue(mappingp(gate));
    if (!mappingp(gate))
    {
        raise_error(sprintf("The authored gate was not targetable: %O",
            target["target edges"]));
    }
    ExpectEq("breach", gate["edge action"]);

    mapping menu = getService("domain")->getTroopsMenu(Player,
        "argalen keep");
    int gateIsNamedInMenu = 0;
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == "campaign-domain-start" &&
            menu[option]["target edge"]["segment"] == "2x0" &&
            menu[option]["target edge"]["direction"] == "north" &&
            strstr(menu[option]["name"], "Breach ") == 0)
        {
            gateIsNamedInMenu = 1;
        }
    }
    ExpectTrue(gateIsNamedInMenu);

    object region = Player->getDomainRegion("argalach castle");
    object gateRoom = region->getEnvironment("2x0");
    object unrelatedRoom = region->getEnvironment("1x0");
    mapping unrelatedExits = exitDestinations(
        unrelatedRoom->getExitDirections()["default"]);
    int initialRevision =
        Player->getDomainTopologyRevision("argalach castle");
    ExpectFalse(member(gateRoom->getExitDirections()["default"], "north"));
    ExpectTrue(member(unrelatedExits, "east"));

    mapping invalidGateAction = gate + ([]);
    invalidGateAction["edge action"] = "damage";
    ExpectFalse(startPlayerDomainCampaign(Player, "argalen keep",
        "argalach castle", attackerId, "gate-as-damage",
        invalidGateAction));
    ExpectTrue(startPlayerDomainCampaign(Player, "argalen keep",
        "argalach castle", attackerId, campaignId, gate));
    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalen keep",
        campaignId, "assault"));
    ExpectTrue(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalach castle", campaignId, "hold"));
    sqlRows("create trigger sharedCampaignSnapshotFailure before update "
        "on npcs for each row signal sqlstate '45000' set message_text="
        "'Injected campaign snapshot failure';");
    mapping failedResult = resolvePlayerDomainCampaign(Player, "argalen keep",
        campaignId);
    ExpectFalse(mappingp(failedResult));
    region = Player->getDomainRegion("argalach castle");
    gateRoom = region->getEnvironment("2x0");
    unrelatedRoom = region->getEnvironment("1x0");
    ExpectFalse(member(gateRoom->getExitDirections()["default"], "north"));
    ExpectFalse(member(Player->getDomainCampaignBreachedEdges(
        "argalach castle"), "2x0:north"));
    ExpectEq(initialRevision,
        Player->getDomainTopologyRevision("argalach castle"));
    sqlRows("drop trigger sharedCampaignSnapshotFailure;");

    mapping result = resolvePlayerDomainCampaign(Player, "argalen keep",
        campaignId);
    ExpectTrue(mappingp(result));
    ExpectTrue(result["breach"]);
    ExpectTrue(result["campaign complete"]);
    ExpectEq(campaignId + ":round:1", result["round id"]);
    ExpectEq("breach", result["edge action"]);
    ExpectEq("completed",
        playerDomainCampaign(Player, "argalen keep")["status"]);
    region = Player->getDomainRegion("argalach castle");
    gateRoom = region->getEnvironment("2x0");
    unrelatedRoom = region->getEnvironment("1x0");
    ExpectTrue(member(gateRoom->getExitDirections()["default"], "north"));
    ExpectTrue(member(region->getEnvironment("2x1")
        ->getExitDirections()["default"], "south"));
    ExpectEq(initialRevision + 1,
        Player->getDomainTopologyRevision("argalach castle"));
    mapping currentUnrelatedExits =
        unrelatedRoom->getExitDirections()["default"];
    ExpectEq(unrelatedExits, exitDestinations(currentUnrelatedExits));
    foreach (string direction, mixed exit in currentUnrelatedExits)
    {
        if (mappingp(exit) && member(exit, "destination"))
        {
            ExpectEq(region, exit["region"]);
        }
    }
    ExpectTrue(member(Player->getDomainCampaignBreachedEdges(
        "argalach castle"), "2x0:north"));

    move_object(Player, gateRoom);
    command("north", Player);
    ExpectEq(region->getEnvironment("2x1"), environment(Player),
        "A successful breach opens ordinary northward movement");
    command("south", Player);
    ExpectEq(gateRoom, environment(Player),
        "The breached passage works in both directions");

    Restored = clone_object("/lib/realizations/player.c");
    Restored->restore("testtroops");
    object restoredRegion = Restored->getDomainRegion("argalach castle");
    ExpectTrue(member(restoredRegion->getEnvironment("2x0")
        ->getExitDirections()["default"], "north"));
    ExpectTrue(member(restoredRegion->getEnvironment("2x1")
        ->getExitDirections()["default"], "south"));
    int savedRevision =
        Restored->getDomainTopologyRevision("argalach castle");

    mapping replay = resolvePlayerDomainCampaign(Restored, "argalen keep",
        campaignId);
    ExpectTrue(mappingp(replay));
    ExpectEq(savedRevision,
        Restored->getDomainTopologyRevision("argalach castle"));
    ExpectTrue(member(Restored->getDomainRegion("argalach castle")
        ->getEnvironment("2x0")->getExitDirections()["default"], "north"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerCampaignAgainstArgalachAddsAnchoredDefenseOnce()
{
    setRestoreCaller(this_object());
    Player->addPlayerHolding("argalen keep");

    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping defenderProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "northwest castle tower",
        "blueprint": "Large Square Stone Tower"
    ]);
    string attackerId = "argalen:knight:argalach-defense";
    string defenderId = "argalach:knight:argalach-defense";
    string fortificationRoot =
        "/lib/instances/research/domains/troops/combat/fortifications/root.c";
    string fortificationTree =
        "/lib/instances/research/domains/troops/combat/fortifications.c";
    string emplacementCommand =
        "/lib/instances/research/domains/troops/combat/fortifications/"
        "emplacement-command.c";

    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalach castle",
        "northwest castle tower", "Trebuchet Platform");
    mapping towerProject = Player->getDomainHoldingsForService()
        ["argalach castle"]["upgrades"]["northwest castle tower"];
    towerProject["name"] = "trebuchet northwest castle tower";
    towerProject["construction completion"] = time();
    towerProject["selected sections"] = ([
        "stone tower": ([ "selection": "Large Square Stone Tower" ]),
        "trebuchet platform": ([ "selection": "Trebuchet Platform" ])
    ]);
    towerProject["condition"] = 100;

    Player->seedDomainUnitForTest("argalen keep", attackerId, "knight",
        attackerProvider, 5);
    Player->seedDomainUnitForTest("argalach castle", defenderId, "knight",
        defenderProvider, 5);

    object engineer = Player->addHenchman("argalach castle", ([
        "name": "Argalach Tower Engineer",
        "gender": "female",
        "type": "engineer",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object service = getService("domain");
    ExpectTrue(service->assignHenchmanToFixedEmplacementForPlayer(Player,
        "argalach castle", "northwest castle tower", "Trebuchet Platform",
        engineer->rosterId()), "The fixed emplacement is staffed");
    mapping *roomProjections =
        service->getDomainStationProjectionsForPlayer(Player,
            "argalach castle", "0x2");
    ExpectEq(2, sizeof(roomProjections),
        "the anchored room projects its stationed unit and assigned crew");
    ExpectEq("posted emplacement crew", roomProjections[1]["name"]);

    mapping targets = playerDomainCampaignTargets(Player, "argalen keep",
        attackerId);
    ExpectTrue(member(targets, "argalach castle"));
    mapping target = targets["argalach castle"];
    int compatibilityEdgePresent = 0;
    foreach (mapping candidate in target["target edges"])
    {
        ExpectEq("0x2", candidate["segment"],
            "anchored tower troops defend only their mapped segment");
        ExpectEq(defenderId, candidate["defender unit id"]);
        if (candidate["segment"] == target["target edge"]["segment"] &&
            candidate["direction"] == target["target edge"]["direction"] &&
            candidate["destination"] ==
                target["target edge"]["destination"])
        {
            compatibilityEdgePresent = 1;
        }
    }
    ExpectTrue(compatibilityEdgePresent);
    ExpectEq(target["target edges"][0], target["target edge"]);

    Selector->setLocation("argalen keep");
    Selector->initiateSelector(Player);
    mapping menu = service->getTroopsMenu(Player, "argalen keep");
    string selection = 0;
    foreach (string option in m_indices(menu))
    {
        mapping targetEdge = menu[option]["target edge"];
        if (menu[option]["type"] == "campaign-domain-start" &&
            menu[option]["defender holding"] == "argalach castle" &&
            targetEdge["segment"] == "0x2" &&
            targetEdge["direction"] == "east" &&
            targetEdge["destination"] == "1x2")
        {
            selection = option;
        }
    }
    ExpectTrue(stringp(selection));
    command(selection, Player);

    mapping campaign = playerDomainCampaign(Player, "argalen keep");
    mapping edge = campaign["target edge"];
    ExpectEq("0x2", edge["segment"]);
    ExpectEq("east", edge["direction"]);
    ExpectEq("1x2", edge["destination"]);
    ExpectEq(2, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", "0x2"));
    ExpectEq(2, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", edge["segment"]));
    ExpectEq(0, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", "1x2"));
    Player->addResearchPoints(1);
    ExpectTrue(member(Player->availableResearchTrees(),
        fortificationTree) > -1);
    ExpectTrue(Player->canResearch(fortificationRoot));
    ExpectTrue(Player->initiateResearch(fortificationRoot));
    ExpectTrue(Player->canResearch(emplacementCommand));
    ExpectTrue(Player->initiateResearch(emplacementCommand));
    ExpectEq(4, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", edge["segment"]));

    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalen keep",
        campaign["id"], "assault"));
    ExpectTrue(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalach castle", campaign["id"], "hold"));
    sqlRows("create trigger sharedCampaignSnapshotFailure before update "
        "on npcs for each row signal sqlstate '45000' set message_text="
        "'Injected campaign snapshot failure';");
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Player, "argalen keep",
        campaign["id"])),
        "A failed campaign save must roll back emplacement condition");
    mapping providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    string providerKey = m_indices(providers)[0];
    ExpectEq(100, providers[providerKey]["condition"]);
    mapping structures = service->getCommittedDomainStructuresForPlayer(
        Player, "argalach castle");
    ExpectEq(100, structures["northwest castle tower"]["condition"]);
    sqlRows("drop trigger sharedCampaignSnapshotFailure;");

    mapping result = resolvePlayerDomainCampaign(Player, "argalen keep",
        campaign["id"]);
    mapping defenderBlueprint = service->getTroopBlueprint("knight");
    int troopDefense = 5 * defenderBlueprint["defense"];

    ExpectTrue(mappingp(result));
    ExpectEq(edge, result["target edge"]);
    ExpectEq(4, result["fixed emplacement defense"]);
    ExpectEq(troopDefense + 4, result["defense power"]);
    ExpectTrue(result["breach"]);
    providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    ExpectEq(75, providers[providerKey]["condition"],
        "A successful assault damages the anchored emplacement once");
    structures = service->getCommittedDomainStructuresForPlayer(
        Player, "argalach castle");
    ExpectEq(75, structures["northwest castle tower"]["condition"],
        "A successful assault damages the anchored structure");
    ExpectEq(3, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", edge["segment"]),
        "Emplacement defense scales with its remaining condition");

    playerDomainCampaign(Player, "argalen keep");
    providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    ExpectEq(75, providers[providerKey]["condition"],
        "Campaign replay does not apply the same damage again");
    structures = service->getCommittedDomainStructuresForPlayer(
        Player, "argalach castle");
    ExpectEq(75, structures["northwest castle tower"]["condition"],
        "Campaign replay does not apply structural damage again");

    Player->getDomainHoldingsForService()["argalach castle"]["upgrades"]
        ["northwest castle tower"]["condition"] = 0;
    ExpectEq(0, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", edge["segment"]),
        "A zero-condition emplacement no longer contributes defense");
}

/////////////////////////////////////////////////////////////////////////////
void FailedAssaultAndWithdrawalDoNotDamageFixedEmplacement()
{
    setRestoreCaller(this_object());
    Player->addPlayerHolding("argalen keep");

    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping defenderProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "northwest castle tower",
        "blueprint": "Large Square Stone Tower"
    ]);
    string attackerId = "argalen:knight:failed-emplacement";
    string defenderId = "argalach:knight:failed-emplacement";
    string campaignId = sprintf("failed-emplacement:%d", time());

    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalach castle",
        "northwest castle tower", "Trebuchet Platform");
    mapping towerProject = Player->getDomainHoldingsForService()
        ["argalach castle"]["upgrades"]["northwest castle tower"];
    towerProject["name"] = "trebuchet northwest castle tower";
    towerProject["construction completion"] = time();
    towerProject["selected sections"] = ([
        "stone tower": ([ "selection": "Large Square Stone Tower" ]),
        "trebuchet platform": ([ "selection": "Trebuchet Platform" ])
    ]);

    Player->seedDomainUnitForTest("argalen keep", attackerId, "knight",
        attackerProvider, 3);
    Player->seedDomainUnitForTest("argalach castle", defenderId, "knight",
        defenderProvider, 5);
    object engineer = Player->addHenchman("argalach castle", ([
        "name": "Tower Engineer",
        "gender": "female",
        "type": "engineer",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object service = getService("domain");
    ExpectTrue(service->assignHenchmanToFixedEmplacementForPlayer(Player,
        "argalach castle", "northwest castle tower", "Trebuchet Platform",
        engineer->rosterId()));

    mapping targets = playerDomainCampaignTargets(Player, "argalen keep",
        attackerId);
    mapping target = targets["argalach castle"];
    mapping edge = 0;
    foreach (mapping candidate in target["target edges"])
    {
        if (candidate["segment"] == "0x2" &&
            candidate["direction"] == "east")
        {
            edge = candidate;
        }
    }
    ExpectTrue(mappingp(edge), "The anchored edge is targetable");
    ExpectTrue(startPlayerDomainCampaign(Player, "argalen keep",
        "argalach castle", attackerId, campaignId, edge),
        "The campaign starts");
    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalen keep",
        campaignId, "assault"), "The initial assault order is accepted");
    ExpectTrue(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalach castle", campaignId, "hold"),
        "The defender commits to hold");

    mapping failedAssault = resolvePlayerDomainCampaign(Player,
        "argalen keep", campaignId);
    mapping providers =
        service->getCommittedFixedEmplacementProvidersForPlayer(Player,
            "argalach castle");
    string providerKey = m_indices(providers)[0];
    ExpectTrue(mappingp(failedAssault), "The failed assault resolves");
    ExpectFalse(failedAssault["breach"]);
    ExpectFalse(failedAssault["campaign complete"]);
    ExpectEq(100, providers[providerKey]["condition"]);

    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalen keep",
        campaignId, "withdraw"), "The surviving force can withdraw");
    mapping withdrawal = resolvePlayerDomainCampaign(Player, "argalen keep",
        campaignId);
    providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    ExpectEq("withdraw", withdrawal["order"]);
    ExpectFalse(withdrawal["breach"]);
    ExpectEq(100, providers[providerKey]["condition"]);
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
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Player,
        "argalach castle", campaign["id"])),
        "campaign cannot resolve before planning");
    string assaultSelection = 0;
    mapping orderMenu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");
    foreach (string option in m_indices(orderMenu))
    {
        if (orderMenu[option]["type"] == "campaign-domain-order" &&
            orderMenu[option]["order"] == "assault")
        {
            assaultSelection = option;
        }
    }
    ExpectTrue(stringp(assaultSelection),
        "assault and withdrawal are exposed during planning");
    command(assaultSelection, Player);
    campaign = playerDomainCampaign(Player, "argalach castle");
    ExpectEq("assault", campaign["order"]);
    ExpectFalse(mappingp(resolvePlayerDomainCampaign(Player,
        "argalach castle", campaign["id"])),
        "an assault waits for defender readiness");
    mapping attackingMenu = getService("domain")->getTroopsMenu(Player,
        "argalach castle");
    mapping defenseMenu = getService("domain")->getTroopsMenu(Player,
        "argalen keep");
    string defenseSelection = 0;
    int resolveOptionVisible = 0;
    int readinessNoticeVisible = 0;
    foreach (string option in m_indices(attackingMenu))
    {
        if (attackingMenu[option]["type"] == "campaign-domain-resolve")
        {
            resolveOptionVisible = 1;
        }
        else if (attackingMenu[option]["name"] ==
            "Awaiting defender readiness")
        {
            readinessNoticeVisible = 1;
        }
    }
    ExpectFalse(resolveOptionVisible,
        "attacker menu hides resolution before defender readiness");
    ExpectTrue(readinessNoticeVisible,
        "attacker menu explains the readiness requirement");
    foreach (string option in m_indices(defenseMenu))
    {
        if (defenseMenu[option]["type"] ==
            "campaign-domain-defense-order")
        {
            defenseSelection = option;
        }
    }
    ExpectTrue(stringp(defenseSelection),
        "the defender holding exposes its readiness order");
    Selector->setLocation("argalen keep");
    Selector->initiateSelector(Player);
    command(defenseSelection, Player);
    campaign = playerDomainCampaign(Player, "argalen keep");
    ExpectEq("hold", campaign["defender order"]);
    ExpectFalse(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalen keep", campaign["id"], "withdraw"),
        "the defensive order cannot be replaced");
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
    ExpectFalse(commitPlayerDomainCampaignDefenseOrder(Unauthorized,
        "argalen keep", campaign["id"], "hold"),
        "another player cannot commit the defender order");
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
    ExpectEq("hold", campaign["defender order"],
        "defender readiness persists across restore");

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
void OwnerCombatBonusesAffectCampaignRoundAndReplaySnapshots()
{
    object baselineOwner =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    object bonusOwner =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    object unrelatedOwner =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    string tactician =
        "/lib/instances/traits/educational/tactician.c";
    string unrelatedTrait =
        "/lib/instances/traits/educational/educated.c";

    BonusCampaignOwners += ({ baselineOwner, bonusOwner, unrelatedOwner });
    baselineOwner->Name(sprintf("obbase%d", random(1000000000)));
    bonusOwner->Name(sprintf("obbonus%d", random(1000000000)));
    unrelatedOwner->Name(sprintf("obunrelated%d", random(1000000000)));
    createTestPlayerAccount(baselineOwner->RealName());
    createTestPlayerAccount(bonusOwner->RealName());
    createTestPlayerAccount(unrelatedOwner->RealName());
    baselineOwner->Race("human");
    bonusOwner->Race("human");
    unrelatedOwner->Race("human");

    mapping baseline = resolveOwnerBonusCampaign(baselineOwner, 0,
        "knight", "knight");
    mapping withBonus = resolveOwnerBonusCampaign(bonusOwner, tactician,
        "knight", "knight");
    mapping withUnrelatedBonus = resolveOwnerBonusCampaign(unrelatedOwner,
        unrelatedTrait, "knight", "knight");
    mapping baseResult = baseline["result"];
    mapping bonusResult = withBonus["result"];
    mapping unrelatedResult = withUnrelatedBonus["result"];
    mapping bonusCampaign = withBonus["campaign"];

    ExpectTrue(mappingp(baseResult));
    ExpectTrue(mappingp(bonusResult));
    ExpectTrue(mappingp(unrelatedResult));
    ExpectTrue(mappingp(withBonus["replay"]));
    ExpectTrue(mappingp(bonusCampaign));
    if (mappingp(baseResult) && mappingp(bonusResult) &&
        mappingp(unrelatedResult) && mappingp(withBonus["replay"]) &&
        mappingp(bonusCampaign))
    {
        ExpectEq(baseResult["attack power"],
            unrelatedResult["attack power"]);
        ExpectEq(baseResult["defense power"],
            unrelatedResult["defense power"]);
        ExpectEq(baseResult["attacker attack bonus"],
            unrelatedResult["attacker attack bonus"]);
        ExpectEq(baseResult["defender defense bonus"],
            unrelatedResult["defender defense bonus"]);

        ExpectEq(baseResult["attacker attack bonus"] + 4,
            bonusResult["attacker attack bonus"]);
        ExpectEq(baseResult["defender defense bonus"] + 4,
            bonusResult["defender defense bonus"]);
        ExpectTrue(bonusResult["attack power"] >
            baseResult["attack power"]);
        ExpectTrue(bonusResult["defense power"] >
            baseResult["defense power"]);
        ExpectEq(bonusResult["attack power"],
            withBonus["replay"]["attack power"]);
        ExpectEq(bonusResult["defense power"],
            withBonus["replay"]["defense power"]);
        ExpectEq(2, bonusCampaign["round"]);
        ExpectEq(0, bonusCampaign["attacker attack bonus"]);
        ExpectEq(0, bonusCampaign["defender defense bonus"]);
    }
}

/////////////////////////////////////////////////////////////////////////////
void InfantryResearchIsScopedInCampaignSnapshots()
{
    object researchOwner =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    string infantryRoot =
        "/lib/instances/research/domains/troops/combat/infantry/root.c";
    string infantryAttack =
        "/lib/instances/research/domains/troops/combat/infantry/"
        "infantry-attack.c";
    mapping campaign = ([]);
    mapping result = ([]);
    mapping replay = ([]);

    BonusCampaignOwners += ({ researchOwner });
    researchOwner->Name(sprintf("infantry%d", random(1000000000)));
    createTestPlayerAccount(researchOwner->RealName());
    researchOwner->Race("human");
    researchOwner->addResearchPoints(10);
    researchOwner->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    ExpectTrue(researchOwner->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c"));
    ExpectTrue(researchOwner->canResearch(infantryRoot));
    ExpectTrue(researchOwner->initiateResearch(infantryRoot));
    ExpectTrue(researchOwner->canResearch(infantryAttack));
    ExpectTrue(researchOwner->initiateResearch(infantryAttack));

    campaign = resolveOwnerBonusCampaign(researchOwner, 0, "spearman",
        "knight");
    result = mappingp(campaign) ? campaign["result"] : 0;
    replay = mappingp(campaign) ? campaign["replay"] : 0;
    ExpectTrue(mappingp(result));
    ExpectTrue(mappingp(replay));
    if (mappingp(result) && mappingp(replay))
    {
        ExpectEq(1, result["attacker attack bonus"],
            "Infantry training applies to a spearman formation");
        ExpectEq(0, result["defender defense bonus"],
            "Infantry training does not affect a knight formation");
        ExpectEq(result["attacker attack bonus"],
            replay["attacker attack bonus"],
            "Campaign replay retains the sampled research modifier");
    }
}

/////////////////////////////////////////////////////////////////////////////
void UnitCommandersPersistAndApplyBonusesToCampaignReplay()
{
    object service = getService("domain");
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
    string attackerId = "commander-attacker-" + to_string(time());
    string defenderId = "commander-defender-" + to_string(time());
    string campaignId = sprintf("commander-replay:%d", time());
    string tactician =
        "/lib/instances/traits/educational/tactician.c";

    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", attackerId, "knight",
        attackerProvider, 5);
    Player->seedDomainUnitForTest("argalen keep", defenderId, "knight",
        defenderProvider, 5);

    object attackerCommander = Player->addHenchman("argalach castle", ([
        "name": "Attacker Commander",
        "type": "soldier",
        "persona": "mage",
        "level": 10,
        "activity": "idle",
        "traits": ({ tactician })
    ]));
    object defenderCommander = Player->addHenchman("argalen keep", ([
        "name": "Defender Commander",
        "type": "soldier",
        "persona": "mage",
        "level": 10,
        "activity": "idle",
        "traits": ({ tactician })
    ]));
    string attackerCommanderId = attackerCommander->rosterId();
    string defenderCommanderId = defenderCommander->rosterId();

    ExpectFalse(service->canAssignDomainUnitCommanderForPlayer(Player,
        "argalach castle", attackerId, "not-rostered"));
    ExpectTrue(service->canAssignDomainUnitCommanderForPlayer(Player,
        "argalach castle", attackerId, attackerCommanderId));

    mapping menu = service->getTroopsMenu(Player, "argalach castle");
    string assignment = 0;
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == "assign-unit-commander" &&
            menu[option]["unit id"] == attackerId &&
            menu[option]["roster id"] == attackerCommanderId)
        {
            assignment = option;
        }
    }
    ExpectTrue(stringp(assignment));
    Selector->initiateSelector(Player);
    command(assignment, Player);
    ExpectTrue(service->assignDomainUnitCommanderForPlayer(Player,
        "argalen keep", defenderId, defenderCommanderId));

    mapping assigned = Player->getDomainUnitRosterForService(
        "argalach castle")["units"][attackerId];
    ExpectEq(attackerCommanderId, assigned["commander id"]);
    ExpectFalse(objectp(assigned["commander id"]));
    ExpectEq("domain unit commander", attackerCommander->activity());
    ExpectFalse(service->canAssignDomainUnitCommanderForPlayer(Player,
        "argalach castle", attackerId, attackerCommanderId));

    Player->save();
    mapping savedDomains = Player->snapshotDomainsForTest();
    Restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    Restored->Name("testtroops");
    Restored->restore("testtroops");
    Restored->restoreDomainsForTest(savedDomains);
    Restored->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Restored->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c");
    mapping restoredRoster = Restored->getDomainUnitRoster(
        "argalach castle");
    mapping restoredUnit = mappingp(restoredRoster) &&
        member(restoredRoster, attackerId) ?
        restoredRoster[attackerId] : 0;
    ExpectTrue(mappingp(restoredUnit),
        sprintf("Restored attacker roster: %O", restoredRoster));
    object restoredCommander =
        Restored->getHenchmanById(attackerCommanderId);
    if (mappingp(restoredUnit))
    {
        ExpectEq(attackerCommanderId, restoredUnit["commander id"]);
    }
    ExpectTrue(objectp(restoredCommander));
    if (objectp(restoredCommander))
    {
        ExpectEq("domain unit commander", restoredCommander->activity());
    }

    mapping targets = playerDomainCampaignTargets(Restored,
        "argalach castle", attackerId);
    mapping target = mappingp(targets) ?
        targets["argalen keep"] : 0;
    ExpectTrue(mappingp(target), sprintf("Campaign targets: %O", targets));
    if (mappingp(target))
    {
        ExpectTrue(startPlayerDomainCampaign(Restored, "argalach castle",
            "argalen keep", attackerId, campaignId,
            target["target edge"]));
    }
    ExpectTrue(service->commitPlayerDomainCampaignOrder(Restored,
        Restored->getDomainHoldingsForService(), "argalach castle",
        campaignId, "assault"));
    ExpectTrue(service->commitPlayerDomainCampaignDefenseOrder(Restored,
        Restored->getDomainHoldingsForService(), "argalen keep",
        campaignId, "hold"));
    Restored->save();

    mapping campaignSnapshot = Restored->snapshotDomainsForTest();
    Retry = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    Retry->Name("testtroops");
    Retry->restore("testtroops");
    Retry->restoreDomainsForTest(campaignSnapshot);
    mapping result = resolvePlayerDomainCampaign(Retry, "argalach castle",
        campaignId);
    ExpectTrue(mappingp(result));
    if (mappingp(result))
    {
        int ownerAttackBonus = to_int(
            service->getOwnerCombatBonusForDomainUnit(Retry, "knight",
                "attack") * 100.0);
        int ownerDefenseBonus = to_int(
            service->getOwnerCombatBonusForDomainUnit(Retry, "knight",
                "defense") * 100.0);
        ExpectEq(ownerAttackBonus + result["attacker commander bonus"],
            result["attacker attack bonus"],
            "Attacker bonus includes owner and commander contributions");
        ExpectEq(ownerDefenseBonus + result["defender commander bonus"],
            result["defender defense bonus"],
            "Defender bonus includes owner and commander contributions");
        ExpectEq(4, result["attacker commander bonus"]);
        ExpectEq(4, result["defender commander bonus"]);
        mapping retryRoster = Retry->getDomainUnitRoster(
            "argalach castle");
        mapping retryAttacker = mappingp(retryRoster) &&
            member(retryRoster, attackerId) ?
            retryRoster[attackerId] : 0;
        ExpectTrue(mappingp(retryAttacker),
            sprintf("Replay attacker roster: %O", retryRoster));
        int attackerStrength = mappingp(retryAttacker) ?
            retryAttacker["strength"] : 0;
        mapping replay = service->resolvePlayerDomainCampaign(Retry,
            Retry->getDomainHoldingsForService(), "argalach castle",
            campaignId, result["round id"]);
        ExpectEq(result["attack power"], replay["attack power"]);
        ExpectEq(result["defense power"], replay["defense power"]);
        ExpectEq(attackerStrength, Retry->getDomainUnitRoster(
            "argalach castle")[attackerId]["strength"]);
    }
}

/////////////////////////////////////////////////////////////////////////////
void UnavailableUnitCommanderDoesNotBlockOrModifyCampaignResolution()
{
    object service = getService("domain");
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
    string attackerId = "commander-missing-attacker-" + to_string(time());
    string defenderId = "commander-missing-defender-" + to_string(time());
    string campaignId = sprintf("commander-unavailable:%d", time());
    string tactician =
        "/lib/instances/traits/educational/tactician.c";

    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", attackerId, "knight",
        attackerProvider, 5);
    Player->seedDomainUnitForTest("argalen keep", defenderId, "knight",
        defenderProvider, 5);
    object commander = Player->addHenchman("argalach castle", ([
        "name": "Unavailable Commander",
        "type": "soldier",
        "persona": "mage",
        "level": 10,
        "activity": "idle",
        "traits": ({ tactician })
    ]));
    string commanderId = commander->rosterId();

    ExpectTrue(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", attackerId, commanderId));
    mapping targets = playerDomainCampaignTargets(Player,
        "argalach castle", attackerId);
    ExpectTrue(startPlayerDomainCampaign(Player, "argalach castle",
        "argalen keep", attackerId, campaignId,
        targets["argalen keep"]["target edge"]));
    ExpectTrue(commitPlayerDomainCampaignOrder(Player, "argalach castle",
        campaignId, "assault"));
    ExpectTrue(commitPlayerDomainCampaignDefenseOrder(Player,
        "argalen keep", campaignId, "hold"));
    ExpectTrue(service->removeHenchmanForPlayer(Player, "argalach castle",
        commanderId));
    ExpectEq(commanderId, Player->getDomainUnitRosterForService(
        "argalach castle")["units"][attackerId]["commander id"]);
    ExpectFalse(objectp(service->getAssignedDomainUnitCommanderForPlayer(
        Player, "argalach castle",
        Player->getDomainUnitRosterForService("argalach castle")
            ["units"][attackerId])));

    mapping result = resolvePlayerDomainCampaign(Player, "argalach castle",
        campaignId);
    ExpectTrue(mappingp(result));
    if (mappingp(result))
    {
        ExpectTrue(result["campaign complete"]);
        ExpectEq(commanderId,
            result["attacker unit"]["commander id"]);
        ExpectEq(0, result["attacker commander bonus"]);
        ExpectEq(0, result["attacker attack bonus"]);
        ExpectFalse(stringp(Player->getDomainUnitRosterForService(
            "argalach castle")["units"][attackerId]["commander id"]));
        ExpectFalse(mappingp(commander->dutyAssignment()));
        mapping replay = service->resolvePlayerDomainCampaign(Player,
            Player->getDomainHoldingsForService(), "argalach castle",
            campaignId, result["round id"]);
        ExpectEq(result["attacker attack bonus"],
            replay["attacker attack bonus"]);
        ExpectFalse(stringp(Player->getDomainUnitRosterForService(
            "argalach castle")["units"][attackerId]["commander id"]));
    }
}

/////////////////////////////////////////////////////////////////////////////
void RemovedCommanderIsClearedWhenNpcEnclaveCampaignSettles()
{
    object service = getService("domain");
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "enclave-commander-removed-" + to_string(time());
    string campaignId = sprintf("enclave-commander-removed:%d", time());

    service->resetNpcEnclaveForTesting();
    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    object commander = Player->addHenchman("argalach castle", ([
        "name": "Removed Enclave Commander",
        "type": "soldier",
        "persona": "mage",
        "level": 10,
        "activity": "idle"
    ]));
    string commanderId = commander->rosterId();
    mapping roster = Player->getDomainUnitRosterForService(
        "argalach castle");

    ExpectTrue(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", unitId, commanderId));
    ExpectTrue(startNpcEnclaveCampaign(Player, "argalach castle", unitId,
        campaignId));
    ExpectTrue(service->removeHenchmanForPlayer(Player, "argalach castle",
        commanderId));
    ExpectEq(commanderId, roster["units"][unitId]["commander id"]);
    ExpectFalse(mappingp(commander->dutyAssignment()));

    mapping campaign = Player->getActiveDomainCampaign("argalach castle");
    mapping result = 0;
    for (int round = 0; round < 10 && campaign["status"] == "orders";
        round++)
    {
        ExpectTrue(commitNpcEnclaveCampaignOrder(Player, "argalach castle",
            campaignId, unitId, "attack"));
        result = resolveNpcEnclaveCampaign(Player, "argalach castle",
            campaignId);
        campaign = Player->getActiveDomainCampaign("argalach castle");
    }

    ExpectTrue(mappingp(result));
    ExpectTrue(result["success"]);
    ExpectEq("resolved", campaign["status"]);
    ExpectFalse(stringp(roster["units"][unitId]["commander id"]));
    ExpectFalse(mappingp(commander->dutyAssignment()));
    ExpectFalse(objectp(Player->getHenchmanById(commanderId)));
}

/////////////////////////////////////////////////////////////////////////////
void UnitCommanderAssignmentRevisionRollsBackOnSaveFailure()
{
    object service = getService("domain");
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "commander-revision-unit-" + to_string(time());

    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    object commander = Player->addHenchman("argalach castle", ([
        "name": "Revision Commander",
        "type": "soldier",
        "persona": "swordsman",
        "level": 10,
        "activity": "idle"
    ]));
    string commanderId = commander->rosterId();
    mapping roster = Player->getDomainUnitRosterForService(
        "argalach castle");
    int originalRevision = roster["revision"];

    Player->failDomainSnapshotSaveForTest(1);
    ExpectFalse(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", unitId, commanderId),
        "Failed snapshot saves must reject the assignment");
    Player->failDomainSnapshotSaveForTest(0);
    ExpectEq(originalRevision, roster["revision"],
        "Failed saves must preserve the roster revision");
    ExpectFalse(stringp(roster["units"][unitId]["commander id"]));
    ExpectEq("idle", commander->activity(),
        "Failed saves must release the uncommitted commander duty");

    Player->failDomainSnapshotSaveForTest(0);
    ExpectTrue(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", unitId, commanderId),
        "Snapshot persistence failed: " +
            Player->domainSnapshotSaveFailureForTest());
    ExpectEq(originalRevision + 1, roster["revision"]);
    ExpectTrue(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", unitId, 0));
    ExpectEq(originalRevision + 2, roster["revision"]);
    ExpectFalse(stringp(roster["units"][unitId]["commander id"]));
    ExpectEq("idle", commander->activity());
    ExpectFalse(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", unitId, 0));
    ExpectEq(originalRevision + 2, roster["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void RemovingStationedCommanderReleasesItsUnitAssignment()
{
    object service = getService("domain");
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "commander-removal-unit-" + to_string(time());

    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    object commander = Player->addHenchman("argalach castle", ([
        "name": "Removed Commander",
        "type": "soldier",
        "persona": "swordsman",
        "level": 10,
        "activity": "idle"
    ]));
    string commanderId = commander->rosterId();
    mapping roster = Player->getDomainUnitRosterForService(
        "argalach castle");
    int originalRevision = roster["revision"];

    ExpectTrue(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", unitId, commanderId));
    ExpectEq(originalRevision + 1, roster["revision"]);
    ExpectTrue(service->removeHenchmanForPlayer(Player, "argalach castle",
        commanderId));
    ExpectFalse(stringp(roster["units"][unitId]["commander id"]));
    ExpectEq(originalRevision + 2, roster["revision"]);
    ExpectFalse(mappingp(commander->dutyAssignment()));

    object replacement = Player->addHenchman("argalach castle", ([
        "name": "Replacement Commander",
        "type": "soldier",
        "persona": "swordsman",
        "level": 10,
        "activity": "idle"
    ]));
    string replacementId = replacement->rosterId();
    ExpectTrue(service->assignDomainUnitCommanderForPlayer(Player,
        "argalach castle", unitId, replacementId));
    ExpectEq(replacementId, roster["units"][unitId]["commander id"]);
    ExpectEq("domain unit commander", replacement->activity());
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
void TroopManagementReassignsUnitsToCompletedStations()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:station-selector";
    completeUnitStation("argalach castle", "keep",
        "Tall Square Stone Keep");
    completeUnitStation("argalach castle", "east tower",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    Selector->initiateSelector(Player);

    string option = stationOption(unitId, "east tower");
    ExpectTrue(stringp(option));
    ExpectSubStringMatch("Available capacity before assignment: 5 of 5",
        getService("domain")->getTroopsMenu(Player,
            "argalach castle")[option]["description"]);

    int originalRevision =
        Player->getDomainUnitRosterForService("argalach castle")["revision"];
    command(option, Player);

    mapping unit = Player->getDomainUnitRoster("argalach castle")[unitId];
    ExpectEq("keep", unit["home provider"]["section"]);
    ExpectEq("east tower", unit["station"]["section"]);
    ExpectEq(originalRevision + 1,
        Player->getDomainUnitRosterForService("argalach castle")["revision"]);
    ExpectSubStringMatch("is now stationed at east tower",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void StationAssignmentRollsBackWhenSnapshotSaveFails()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    string unitId = "argalach:keep:knight:station-save";
    string secondUnitId = "argalach:west-tower:knight:station-save";
    completeUnitStation("argalach castle", "keep",
        "Tall Square Stone Keep");
    completeUnitStation("argalach castle", "east tower",
        "Tall Square Stone Keep");
    completeUnitStation("argalach castle", "south tower",
        "Tall Square Stone Keep");
    completeUnitStation("argalach castle", "west tower",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", unitId, "knight",
        provider, 5);
    mapping secondProvider = provider + (["section": "west tower"]);
    Player->seedDomainUnitForTest("argalach castle", secondUnitId, "knight",
        secondProvider, 3);
    mapping roster = Player->getDomainUnitRosterForService(
        "argalach castle");
    int originalRevision = roster["revision"];
    object service = getService("domain");
    mapping station = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "east tower",
        "blueprint": "Tall Square Stone Keep"
    ]);

    mapping targetProject = Player->getDomainHoldingsForService()
        ["argalach castle"]["upgrades"]["east tower"];
    targetProject["construction completion"] = time() + 60;
    ExpectFalse(service->stationDomainUnitForPlayer(Player,
        "argalach castle", unitId, station));
    ExpectEq(originalRevision, roster["revision"]);
    targetProject["construction completion"] = time() - 1;

    Player->failDomainSnapshotSaveForTest(1);
    ExpectFalse(service->stationDomainUnitForPlayer(Player,
        "argalach castle", unitId, station));
    ExpectEq("keep", roster["units"][unitId]["station"]["section"]);
    ExpectEq(originalRevision, roster["revision"]);

    Player->failDomainSnapshotSaveForTest(0);
    ExpectTrue(service->stationDomainUnitForPlayer(Player,
        "argalach castle", unitId, station));
    ExpectEq("east tower", roster["units"][unitId]["station"]["section"]);
    ExpectEq(originalRevision + 1, roster["revision"]);
    ExpectFalse(service->stationDomainUnitForPlayer(Player,
        "argalach castle", secondUnitId, station));
    ExpectEq("west tower",
        roster["units"][secondUnitId]["station"]["section"]);
    ExpectEq(originalRevision + 1, roster["revision"]);

    Player->getDomainHoldingsForService()
        ["argalach castle"]["active domain campaign"] = "campaign:locked";
    station["section"] = "south tower";
    ExpectFalse(service->stationDomainUnitForPlayer(Player,
        "argalach castle", unitId, station));
    ExpectEq("east tower", roster["units"][unitId]["station"]["section"]);
    ExpectEq(originalRevision + 1, roster["revision"]);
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

/////////////////////////////////////////////////////////////////////////////
void ConsentingPlayerCampaignReservesOrdersAndSettlesOnce()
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
    string attackerId = "argalach:keep:knight:pvp";
    string defenderId = "argalen:keep:knight:pvp";
    string firstId = sprintf("pvp-consent:%d:%d", time(),
        random(1000000000));
    string expiryId = firstId + ":expiry";
    string defaultId = firstId + ":default";
    string edgeId = 0;
    mapping *edges = ({});
    mapping edge = 0;
    mapping menu = ([]);
    string selection = 0;
    object service = getService("domain");
    object access = clone_object("/lib/modules/secure/dataAccess.c");

    createTestPlayerAccount("pvp-opponent");
    Opponent = clone_object("/lib/tests/support/services/mockPlayer.c");
    Opponent->Name("pvp-opponent");
    Opponent->Race("human");
    Opponent->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Opponent->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c");
    Opponent->addPlayerHolding("argalen keep");

    Player->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Opponent->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalach castle", attackerId, "knight",
        attackerProvider, 5);
    Opponent->seedDomainUnitForTest("argalen keep", defenderId, "knight",
        defenderProvider, 5);

    edges = service->getPlayerCampaignEdges(Opponent, "argalen keep");
    ExpectTrue(sizeof(edges) > 0, "the target uses its authored map edges");
    edge = edges[0];
    edgeId = edge["segment"] + ":" + edge["direction"];
    ExpectTrue(service->proposePlayerDomainCampaign(Player, Opponent,
        "argalach castle", "argalen keep", attackerId, firstId, edge));
    ExpectEq("stationed",
        Player->getDomainUnitRoster("argalach castle")[attackerId]["status"],
        "a proposal does not reserve the attack force");
    ExpectEq("stationed",
        Opponent->getDomainUnitRoster("argalen keep")[defenderId]["status"],
        "a proposal does not reserve the defense force");

    menu = service->getTroopsMenu(Opponent, "argalen keep");
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == "campaign-domain-accept" &&
            menu[option]["campaign"] == firstId &&
            menu[option]["unit id"] == defenderId)
        {
            selection = option;
        }
    }
    ExpectTrue(stringp(selection),
        "the defender can accept through troop management");
    OpponentSelector =
        clone_object("/lib/modules/domains/troopsSelector.c");
    OpponentSelector->setLocation("argalen keep");
    move_object(OpponentSelector, Opponent);
    OpponentSelector->initiateSelector(Opponent);
    command(selection, Opponent);

    ExpectEq("mustered",
        Player->getDomainUnitRoster("argalach castle")[attackerId]["status"],
        "acceptance reserves the attacker unit");
    ExpectEq("mustered",
        Opponent->getDomainUnitRoster("argalen keep")
            [defenderId]["status"],
        "acceptance reserves the defender unit");
    ExpectFalse(Player->musterDomainUnit("argalach castle", attackerId,
        "conflicting-expedition"),
        "the active engagement locks the attacking holding");
    ExpectFalse(Opponent->musterDomainUnit("argalen keep", defenderId,
        "conflicting-expedition"),
        "the active engagement locks the defending holding");
    ExpectTrue(service->commitConsentingDomainCampaignOrder(Opponent,
        "argalen keep", firstId, "defender", "hold",
        firstId + ":round:1"));
    ExpectTrue(service->commitConsentingDomainCampaignOrder(Player,
        "argalach castle", firstId, "attacker", "assault",
        firstId + ":round:1"));
    mapping result = service->resolveConsentingPlayerDomainCampaign(
        Opponent, "argalen keep", firstId, firstId + ":round:1");
    ExpectTrue(mappingp(result));
    ExpectEq("completed",
        access->loadSharedCampaign(firstId)["status"],
        "the result is persisted before side effects");
    ExpectTrue(service->getConsentingPlayerDomainCampaign(Player,
        "argalach castle")["effects applied"],
        "the attacker's side settles without the defender's session");
    ExpectTrue(member(Opponent->getDomainCampaignDamagedEdges(
        "argalen keep"), edgeId));
    ExpectEq(4, Player->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq(4, Opponent->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);
    mapping replay = service->resolveConsentingPlayerDomainCampaign(
        Player, "argalach castle", firstId, firstId + ":round:1");
    ExpectEq(result["objective"], replay["objective"]);
    ExpectEq(4, Player->getDomainUnitRoster("argalach castle")
        [attackerId]["strength"]);
    ExpectEq(4, Opponent->getDomainUnitRoster("argalen keep")
        [defenderId]["strength"]);

    edges = service->getPlayerCampaignEdges(Opponent, "argalen keep");
    edge = edges[0];
    ExpectTrue(service->proposePlayerDomainCampaign(Player, Opponent,
        "argalach castle", "argalen keep", attackerId, expiryId, edge));
    ExpectTrue(service->acceptPlayerDomainCampaign(Opponent, "argalen keep",
        expiryId, defenderId));
    mapping expired = access->loadSharedCampaign(expiryId);
    mapping expiredPayload = expired["payload"] + ([
        "deadline": time() - 1
    ]);
    expired = access->compareAndSwapSharedCampaign(expiryId,
        expired["revision"], "active", expiredPayload);
    ExpectTrue(mappingp(expired),
        "the test deadline update is persisted");
    mapping offlineAttacker = copyCampaignTestValue(
        Player->snapshotDomainsForTest()) +
        ([ "name": Player->RealName() ]);
    ExpectEq(expiryId,
        offlineAttacker["holdings"]["argalach castle"]
            ["active domain campaign"],
        "offline snapshot retains the active attacker marker");
    ExpectEq("campaign:" + expiryId,
        offlineAttacker["holdings"]["argalach castle"]["unit roster"]
            ["units"][attackerId]["deployment"],
        "offline snapshot retains the unit reservation");
    ExpectEq("mustered",
        offlineAttacker["holdings"]["argalach castle"]["unit roster"]
            ["units"][attackerId]["status"],
        "offline snapshot retains the mustered unit status");
    mapping offlineWork = service->processExpiredPvpCampaignsInSnapshot(
        offlineAttacker, time());
    ExpectTrue(offlineWork["changed"],
        "offline due-work releases the committed unit at expiry");
    ExpectEq("cancelled",
        access->loadSharedCampaign(expiryId)["status"],
        "offline expiry cancels an attacker without an order");
    ExpectEq(1, offlineWork["processed"],
        "offline cancellation is counted as due work");
    ExpectEq("stationed",
        offlineAttacker["holdings"]["argalach castle"]["unit roster"]
            ["units"][attackerId]["status"]);
    service->getConsentingPlayerDomainCampaign(Player, "argalach castle");
    ExpectEq("cancelled",
        access->loadSharedCampaign(expiryId)["status"],
        "no attacker order at the deadline cancels the engagement");
    ExpectEq("stationed",
        Player->getDomainUnitRoster("argalach castle")
            [attackerId]["status"]);
    mapping offlineDefenderCancellation = copyCampaignTestValue(
        Opponent->snapshotDomainsForTest()) +
        ([ "name": Opponent->RealName() ]);
    service->processExpiredPvpCampaignsInSnapshot(
        offlineDefenderCancellation, time());
    ExpectEq("stationed",
        offlineDefenderCancellation["holdings"]["argalen keep"]
            ["unit roster"]["units"][defenderId]["status"],
        "offline due-work releases the defender reservation too");
    Opponent->restoreDomainsForTest(offlineDefenderCancellation);
    ExpectEq("stationed",
        Opponent->getDomainUnitRoster("argalen keep")
            [defenderId]["status"]);

    edges = service->getPlayerCampaignEdges(Opponent, "argalen keep");
    edge = edges[0];
    ExpectTrue(service->proposePlayerDomainCampaign(Player, Opponent,
        "argalach castle", "argalen keep", attackerId, defaultId, edge));
    ExpectTrue(service->acceptPlayerDomainCampaign(Opponent, "argalen keep",
        defaultId, defenderId));
    ExpectTrue(service->commitConsentingDomainCampaignOrder(Player,
        "argalach castle", defaultId, "attacker", "assault",
        defaultId + ":round:1"));
    mapping defaultRecord = access->loadSharedCampaign(defaultId);
    mapping defaultPayload = defaultRecord["payload"] + ([
        "deadline": time() - 1
    ]);
    access->compareAndSwapSharedCampaign(defaultId,
        defaultRecord["revision"], "active", defaultPayload);
    mapping offlineDefender = copyCampaignTestValue(
        Opponent->snapshotDomainsForTest()) +
        ([ "name": Opponent->RealName() ]);
    ExpectEq(defaultId,
        offlineDefender["holdings"]["argalen keep"]
            ["defending domain campaign"],
        "offline snapshot retains the active defender marker");
    service->processExpiredPvpCampaignsInSnapshot(offlineDefender, time());
    defaultRecord = access->loadSharedCampaign(defaultId);
    ExpectEq("standing default",
        defaultRecord["payload"]["defender order source"]);
    ExpectEq("hold", defaultRecord["payload"]["defender order"]);
    ExpectFalse(service->commitConsentingDomainCampaignOrder(Opponent,
        "argalen keep", defaultId, "defender", "hold",
        defaultId + ":round:1"),
        "late defense orders cannot replace the default");
    destruct(Opponent);
    Opponent = 0;
    mapping defaultResult = service->resolveConsentingPlayerDomainCampaign(
        Player, "argalach castle", defaultId, defaultId + ":round:1");
    ExpectTrue(mappingp(defaultResult),
        "the standing hold resolves with the defender offline");
    defaultRecord = access->loadSharedCampaign(defaultId);
    ExpectEq("completed", defaultRecord["status"]);
    ExpectEq("standing default",
        defaultRecord["payload"]["defender order source"]);
    Opponent = clone_object("/lib/realizations/player.c");
    Opponent->restore("pvp-opponent");
    ExpectEq(defaultId,
        Opponent->getDomainHoldingsForService()["argalen keep"]
            ["defending domain campaign"]);
    ExpectEq("mustered",
        Opponent->getDomainUnitRoster("argalen keep")
            [defenderId]["status"]);
    ExpectEq("campaign:" + defaultId,
        Opponent->getDomainUnitRoster("argalen keep")
            [defenderId]["deployment"]);
    ExpectTrue(mappingp(defaultRecord["payload"]["result"]));
    defaultPayload = service->getConsentingPlayerDomainCampaign(Opponent,
        "argalen keep");
    ExpectTrue(mappingp(defaultPayload),
        "the restored defender can inspect the completed campaign");
    ExpectEq("defender", defaultPayload["campaign role"]);
    ExpectTrue(defaultPayload["effects applied"],
        "the offline defender settles its saved result on return: " +
            Opponent->domainSnapshotSaveFailureForTest());

    destruct(access);
}

/////////////////////////////////////////////////////////////////////////////
void ConsentingCampaignUsesTheDefenderAtTheMappedSegment()
{
    mapping attackerProvider = ([
        "type": "domain section",
        "holding": "argalen keep",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping keepProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping towerProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "northwest castle tower",
        "blueprint": "Large Square Stone Tower"
    ]);
    string attackerId = "argalen:knight:anchored-pvp";
    string keepDefenderId = "argalach:keep:anchored-pvp";
    string towerDefenderId = "argalach:tower:anchored-pvp";
    string campaignId = sprintf("anchored-pvp:%d:%d", time(),
        random(1000000000));
    mapping *edges = ({});
    mapping edge = 0;
    mapping menu = ([]);
    object service = getService("domain");
    object access = clone_object("/lib/modules/secure/dataAccess.c");

    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalen keep", "keep",
        "Tall Square Stone Keep");
    Player->seedDomainUnitForTest("argalen keep", attackerId, "knight",
        attackerProvider, 5);

    createTestPlayerAccount("pvp-station-opponent");
    Opponent = clone_object("/lib/tests/support/services/mockPlayer.c");
    Opponent->Name("pvp-station-opponent");
    Opponent->Race("human");
    Opponent->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Opponent->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c");
    Opponent->addPlayerHolding("argalach castle");
    Opponent->seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    Opponent->seedDomainCampaignProviderForTest("argalach castle",
        "northwest castle tower", "Trebuchet Platform");
    mapping towerProject = Opponent->getDomainHoldingsForService()
        ["argalach castle"]["upgrades"]["northwest castle tower"];
    towerProject["name"] = "trebuchet northwest castle tower";
    towerProject["construction completion"] = time();
    towerProject["selected sections"] = ([
        "stone tower": ([ "selection": "Large Square Stone Tower" ]),
        "trebuchet platform": ([ "selection": "Trebuchet Platform" ])
    ]);
    Opponent->seedDomainUnitForTest("argalach castle", keepDefenderId,
        "knight", keepProvider, 5);
    Opponent->seedDomainUnitForTest("argalach castle", towerDefenderId,
        "knight", towerProvider, 5);

    edges = service->getPlayerCampaignEdges(Opponent, "argalach castle");
    foreach (mapping candidate in edges)
    {
        if (candidate["segment"] == "0x2" &&
            candidate["direction"] == "east")
        {
            edge = candidate;
        }
    }
    ExpectTrue(mappingp(edge), "the anchored tower edge is targetable");
    ExpectTrue(service->proposePlayerDomainCampaign(Player, Opponent,
        "argalen keep", "argalach castle", attackerId, campaignId, edge));
    mapping record = access->loadSharedCampaign(campaignId);
    ExpectEq(towerDefenderId,
        record["payload"]["defender unit id"]);
    menu = service->getTroopsMenu(Opponent, "argalach castle");
    int eligibleAcceptanceOptions = 0;
    foreach (string option in m_indices(menu))
    {
        if (menu[option]["type"] == "campaign-domain-accept" &&
            menu[option]["campaign"] == campaignId)
        {
            eligibleAcceptanceOptions++;
            ExpectEq(towerDefenderId, menu[option]["unit id"]);
        }
    }
    ExpectEq(1, eligibleAcceptanceOptions);
    ExpectFalse(service->acceptPlayerDomainCampaign(Opponent,
        "argalach castle", campaignId, keepDefenderId),
        "a troop at another anchored station cannot accept");
    ExpectEq("proposed",
        access->loadSharedCampaign(campaignId)["payload"]["phase"]);
    ExpectTrue(service->acceptPlayerDomainCampaign(Opponent,
        "argalach castle", campaignId, towerDefenderId),
        "the posted tower troop can accept");

    destruct(access);
    destruct(Opponent);
    Opponent = 0;
}
