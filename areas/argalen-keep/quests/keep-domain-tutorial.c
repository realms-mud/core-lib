//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
public int additionalBeginQuestRequirements(object quester)
{
    return objectp(quester) &&
        function_exists("getPlayerHoldingLocations", quester) &&
        member(quester->getPlayerHoldingLocations(), "argalen keep") >= 0;
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Keep's Work");
    setDescription("Lord Argalen's optional lessons introduce the existing "
        "domain, research, trade, vehicle, and troop-management systems. "
        "Each lesson advances only after its ordinary player action succeeds.");

    addState("domain management", "Begin with the domain selector and "
        "complete a real construction project. Normal research, labor, "
        "material, and holding requirements still apply; a project that is "
        "only pending does not complete this lesson.");
    addState("staff", "Learn Basic Hiring and recruit a paid apprentice or "
        "journeyman through the holding's hiring menu. The one-time fee and "
        "normal holding ownership checks apply.");
    addState("staff duties", "Use the task menu to assign the newly hired "
        "staff member to general duties at the holding. The assignment is "
        "saved, but general duties do not yet run facility or production "
        "work.");
    addState("staff release", "Release the assigned worker through the task "
        "menu. The worker's normal duty and availability must update.");
    addState("staff reassignment", "Assign the released worker to general "
        "duties again through the task menu.");
    addState("research", "Learn Basic Building, Basic Holdings, Basic Tasks, "
        "Basic Troops, "
        "Infantry Research I, Craft Vehicles, Basic Boatbuilding, River "
        "Vessels, Coastal Sailing Vessels, and Vehicle Combat Basics through "
        "the normal research flow. Also unlock Commercial Operations and "
        "learn Market Analysis, Cargo Management, and Route Planning. Each "
        "required entry must be completed; unrelated research does not count. "
        "Normal prerequisites and costs still apply.");
    addState("trade", "Buy a real commodity through the local-market trade "
        "selector. The normal quote, cargo, and payment checks apply.");
    addState("trade sale", "Sell that commodity back through the local-market "
        "trade selector. The normal quote, cargo, and market-budget checks "
        "apply.");
    addState("bank", "Complete a real bank transaction through the bank "
        "selector. Deposit, withdraw, borrow, and repay through the normal "
        "selector; each transaction must succeed and save.");
    addState("bank withdrawal", "Withdraw a positive amount from the bank "
        "through the normal bank selector.");
    addState("bank loan", "Borrow a positive amount through the normal bank "
        "selector.");
    addState("bank repayment", "Repay part or all of the loan through the "
        "normal bank selector.");
    addState("warehouse storage", "Move an eligible commodity from a local "
        "vehicle into the port warehouse through the normal transfer "
        "selector. The stock must be stored successfully.");
    addState("warehouse withdrawal", "Load the stored commodity back into "
        "a local vehicle through the normal warehouse transfer selector.");
    addState("trade shipment", "Use the travel selector to dispatch a "
        "player-led sale shipment to a port that buys the commodity. The "
        "lesson advances only after the journey arrives and the market sale "
        "is saved.");
    addState("mining production", "Complete a mining company in an owned "
        "holding, recruit an apprentice miner and foreman, and assign both "
        "through the normal task menu to start its finite production order.");
    addState("mining logistics", "Link the mining company to an existing "
        "anchored port warehouse and transfer produced stock through the "
        "normal stock selector. Production and warehouse capacity still "
        "limit the transfer.");
    addState("resource site capture", "At the authored gold vein near "
        "Argalen Keep, use harvest tag to capture it for argalach castle. "
        "Only explicitly marked sites can be captured, and one site can "
        "belong to only one holding.");
    addState("resource site production", "Assign an idle miner and foreman "
        "to the captured vein through the holding task menu. Its reserve and "
        "stock capacity bound production; releasing either worker stops it.");
    addState("resource site logistics", "Link the captured vein to the "
        "existing Eledhel warehouse and transfer its gold through the "
        "resource-site stock selector. Captured resources no longer yield "
        "manual harvest.");
    addState("crew assignment", "Hire or select an eligible local worker and "
        "assign them to a real vessel crew slot through the crew selector.");
    addState("contracts", "Accept a real contract and deliver its required "
        "goods using an assigned vehicle. The lesson advances only after "
        "the full delivery and reward are saved.");
    addState("vehicle", "Purchase a real maritime vessel through the vehicle "
        "selector for the Eledhel-Ethyl-Tirath route. The vessel's normal "
        "price and prerequisites apply.");
    addState("troops", "Start the Raider Frontier campaign through troop "
        "management. A stationed unit must come from an existing provider; "
        "starting the campaign deploys the eligible force.");
    addState("campaign", "Lead the mustered force against the Raider "
        "Frontier Enclave through troop management. Commit its campaign "
        "orders and resolve the real battle; casualties and the enclave "
        "outcome follow normal campaign rules.");
    addState("vehicle combat", "Resolve a real pirate or bandit encounter "
        "during vehicle travel. Choose a tactical order and accept its "
        "normal vehicle and cargo consequences.");
    addState("vehicle repair", "After the journey arrives, repair the "
        "damaged vessel through the normal vehicle-management Repair "
        "option. The ordinary cost is 5 gold per missing structure point; "
        "only a successful repair completes this lesson.");
    addState("completed", "You have managed a domain, hired, assigned, "
        "released, and reassigned staff, completed research and trade, "
        "stored, retrieved, and shipped warehouse cargo, produced and hauled "
        "mine stock, captured, staffed, and hauled a finite resource site, "
        "assigned vehicle crew, "
        "mustered troops, won a "
        "campaign, and resolved a vehicle encounter, completing any required "
        "hull repair through the normal vehicle-management menu.", 0,
        "success");

    addTransition("domain management", "staff",
        "onDomainProjectCompleted");
    addTransition("staff", "staff duties", "onDomainHenchmanHired");
    addTransition("staff duties", "staff release", "onDomainDutyAssigned");
    addTransition("staff release", "staff reassignment",
        "onDomainDutyReleased");
    addTransition("staff reassignment", "research", "onDomainDutyAssigned");
    addTransition("research", "vehicle", "onResearchActionCompleted");
    addTransition("vehicle", "trade", "onVehiclePurchased");
    addTransition("trade", "trade sale", "onTradeOrderSettled");
    addTransition("trade sale", "bank", "onTradeOrderSettled");
    addTransition("bank", "bank withdrawal", "onBankDepositCompleted");
    addTransition("bank withdrawal", "bank loan",
        "onBankWithdrawalCompleted");
    addTransition("bank loan", "bank repayment", "onBankLoanTaken");
    addTransition("bank repayment", "warehouse storage",
        "onBankDebtRepaid");
    addTransition("warehouse storage", "warehouse withdrawal",
        "onWarehouseStockStored");
    addTransition("warehouse withdrawal", "trade shipment",
        "onWarehouseStockLoaded");
    addTransition("trade shipment", "mining production",
        "onHaulingOrderCompleted");
    addTransition("mining production", "mining logistics",
        "onMiningWorkOrderStarted");
    addTransition("mining logistics", "resource site capture",
        "onMiningStockTransferred");
    addTransition("resource site capture", "resource site production",
        "onResourceSiteCaptured");
    addTransition("resource site production", "resource site logistics",
        "onResourceSiteWorkStarted");
    addTransition("resource site logistics", "crew assignment",
        "onResourceSiteStockTransferred");
    addTransition("crew assignment", "contracts",
        "onVehicleCrewAssigned");
    addTransition("contracts", "troops", "onContractCompleted");
    addTransition("troops", "campaign", "onNpcCampaignStarted");
    addTransition("campaign", "vehicle combat",
        "onNpcCampaignResolved");
    addTransition("vehicle combat", "vehicle repair",
        "onVehicleEncounterNeedsRepair");
    addTransition("vehicle combat", "completed",
        "onVehicleEncounterResolvedWithoutRepair");
    addTransition("vehicle repair", "completed", "onVehicleRepaired");

    setInitialState("domain management");
}
