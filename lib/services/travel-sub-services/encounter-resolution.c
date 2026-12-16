//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask int encounterRoll(mapping overrides, string name, int range)
{
    int ret = random(range);

    if (mappingp(overrides) && member(overrides, name) &&
        intp(overrides[name]) && overrides[name] >= 0 &&
        overrides[name] < range)
    {
        ret = overrides[name];
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int encounterResearchBonus(object user, string bonus)
{
    int ret = objectp(user) &&
        function_exists("researchBonusTo", user) ?
        user->researchBonusTo(bonus) : 0;

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping encounterResult(string order, mapping rolls,
    int damage, int structure, string cargoItem, int cargoQuantity,
    int cargoLost, int continues, string outcome, int round,
    int enemyStrength, int enemyStrengthAfter)
{
    return ([
        "order": order,
        "rolls": rolls,
        "damage": damage,
        "structure after": structure - damage,
        "cargo item": cargoItem,
        "cargo after": sizeof(cargoItem) ?
            cargoQuantity - cargoLost : 0,
        "cargo lost": cargoLost,
        "continues": continues,
        "outcome": outcome,
        "round": round,
        "enemy strength before": enemyStrength,
        "enemy strength after": enemyStrengthAfter,
        "loot": 0
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping engagementResearchBonuses(object user,
    string routeType)
{
    return ([
        "warfare": encounterResearchBonus(user,
            routeType == "maritime" || routeType == "river" ?
                "nautical warfare" : "overland warfare"),
        "attack": encounterResearchBonus(user, "attack"),
        "defense": encounterResearchBonus(user, "defense")
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping engagementResult(object vehicle, int round,
    int enemyStrength, int attack, int enemyDefense, int enemyPower,
    int defenseBonus, mapping rolls)
{
    int enemyDamage = attack - enemyDefense;
    int enemyStrengthAfter = enemyStrength;
    int damage = enemyPower - vehicle->getDefense() - defenseBonus -
        ((attack > enemyDefense) ? 1 : 0);

    if (enemyDamage < 1)
    {
        enemyDamage = 1;
    }
    enemyStrengthAfter -= enemyDamage;
    if (enemyStrengthAfter < 0)
    {
        enemyStrengthAfter = 0;
    }
    if (damage < 1)
    {
        damage = 1;
    }

    return encounterResult("engage", rolls, damage,
        vehicle->getCurrentStructure(), "", 0, 0, 1,
        enemyStrengthAfter ? "engaged" : "victory", round, enemyStrength,
        enemyStrengthAfter);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveEngageEncounter(object user, object vehicle,
    mapping routeInfo, int round, int enemyStrength, mapping overrides,
    int enemyPowerRoll)
{
    int danger = routeInfo["danger"];
    int attackRoll = encounterRoll(overrides, "attack", 5);
    int enemyDefenseRoll = encounterRoll(overrides, "enemy defense",
        (danger / 5) + 1);
    mapping bonuses = engagementResearchBonuses(user, routeInfo["type"]);
    int attack = vehicle->getWeaponPower() + attackRoll +
        bonuses["warfare"] + bonuses["attack"];
    int enemyDefense = 1 + enemyDefenseRoll;
    int enemyPower = 3 + enemyPowerRoll;
    mapping rolls = ([ "enemy power": enemyPowerRoll,
        "attack": attackRoll,
        "enemy defense": enemyDefenseRoll,
        "research warfare bonus": bonuses["warfare"],
        "research attack bonus": bonuses["attack"],
        "research defense bonus": bonuses["defense"] ]);

    return engagementResult(vehicle, round, enemyStrength, attack,
        enemyDefense, enemyPower, bonuses["defense"], rolls);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveGuardEncounter(object user, object vehicle,
    int round, int enemyStrength, int enemyPowerRoll)
{
    int structure = vehicle->getCurrentStructure();
    int defenseBonus = encounterResearchBonus(user, "defense");
    int enemyStrengthAfter = enemyStrength - 1;
    int guardBonus = 3;
    int enemyPower = 3 + enemyPowerRoll;
    int damage = enemyPower - vehicle->getDefense() - defenseBonus -
        guardBonus;
    mapping rolls = ([
        "enemy power": enemyPowerRoll,
        "guard bonus": guardBonus,
        "research defense bonus": defenseBonus
    ]);

    if (enemyStrengthAfter < 0)
    {
        enemyStrengthAfter = 0;
    }
    if (damage < 0)
    {
        damage = 0;
    }

    return encounterResult("guard", rolls, damage, structure, "", 0, 0, 1,
        enemyStrengthAfter ? "guarded" : "victory", round, enemyStrength,
        enemyStrengthAfter);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveFailedRetreat(object vehicle,
    mapping routeInfo, int round, int enemyStrength, mapping overrides,
    int retreatRoll, int enemyPowerRoll)
{
    int danger = routeInfo["danger"];
    int structure = vehicle->getCurrentStructure();
    int damageRoll = encounterRoll(overrides, "retreat damage",
        (danger / 5) + 1);
    int cargoLost = 0;
    string cargoItem = "";
    mapping cargo = vehicle->getCargo();
    int damage = 1 + damageRoll - vehicle->getTradeProtection();
    mapping rolls = ([
        "enemy power": enemyPowerRoll,
        "retreat": retreatRoll,
        "retreat damage": damageRoll
    ]);

    if (damage < 1)
    {
        damage = 1;
    }
    if (sizeof(cargo))
    {
        string *items = m_indices(cargo);
        int cargoIndex = encounterRoll(overrides, "cargo index",
            sizeof(items));
        cargoItem = items[cargoIndex];
        int quantity = cargo[cargoItem];
        int cargoRoll = encounterRoll(overrides, "cargo loss",
            (quantity / 2) + 1);
        cargoLost = 1 + cargoRoll;
        if (cargoLost > quantity)
        {
            cargoLost = quantity;
        }
        rolls["cargo index"] = cargoIndex;
        rolls["cargo loss"] = cargoRoll;
    }

    return encounterResult("retreat", rolls, damage, structure, cargoItem,
        sizeof(cargoItem) ? vehicle->getCargoQuantity(cargoItem) : 0,
        cargoLost, 0, "retreat failed", round, enemyStrength,
        enemyStrength);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveRetreatEncounter(object vehicle,
    mapping routeInfo, int round, int enemyStrength, mapping overrides,
    int enemyPowerRoll)
{
    int retreatRoll = encounterRoll(overrides, "retreat", 100);
    int fleeChance = 30 + (vehicle->getSpeed() * 10);
    mapping ret = ([]);
    mapping rolls = ([ "enemy power": enemyPowerRoll,
        "retreat": retreatRoll ]);

    if (fleeChance > 95)
    {
        fleeChance = 95;
    }

    if (retreatRoll < fleeChance)
    {
        ret = encounterResult("retreat", rolls, 0,
            vehicle->getCurrentStructure(), "", 0, 0, 1, "escaped", round,
            enemyStrength, enemyStrength);
    }
    else
    {
        ret = resolveFailedRetreat(vehicle, routeInfo, round,
            enemyStrength, overrides, retreatRoll, enemyPowerRoll);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveEncounterRound(object user, object vehicle,
    mapping routeInfo, string order, int round, int enemyStrength,
    mapping overrides)
{
    int enemyPowerRoll = encounterRoll(overrides, "enemy power",
        (routeInfo["danger"] / 3) + 1);
    int structure = vehicle->getCurrentStructure();
    mapping ret = ([]);

    if (order == "engage")
    {
        ret = resolveEngageEncounter(user, vehicle, routeInfo, round,
            enemyStrength, overrides, enemyPowerRoll);
    }
    else if (order == "guard")
    {
        ret = resolveGuardEncounter(user, vehicle, round, enemyStrength,
            enemyPowerRoll);
    }
    else if (order == "retreat")
    {
        ret = resolveRetreatEncounter(vehicle, routeInfo, round,
            enemyStrength, overrides, enemyPowerRoll);
    }

    if (mappingp(ret) && ret["damage"] > structure)
    {
        ret["damage"] = structure;
    }
    if (mappingp(ret) && ret["damage"] >= structure)
    {
        ret["outcome"] = "destroyed";
        ret["continues"] = 0;
    }
    if (mappingp(ret))
    {
        ret["structure after"] = structure - ret["damage"];
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping calculateTravelEncounterResult(object user,
    object vehicle, mapping routeInfo, string order, int round,
    int enemyStrength, mapping rollOverrides)
{
    mapping ret = ([]);
    if (objectp(user) && objectp(vehicle) && mappingp(routeInfo) &&
        stringp(routeInfo["type"]) &&
        intp(routeInfo["danger"]) && routeInfo["danger"] >= 0 &&
        routeInfo["danger"] <= 100 && intp(round) && round > 0 &&
        intp(enemyStrength) && enemyStrength > 0 &&
        member(({ "engage", "guard", "retreat" }), order) >= 0)
    {
        ret = resolveEncounterRound(user, vehicle, routeInfo, order, round,
            enemyStrength, rollOverrides);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolveJourneyEncounterOrder(object user,
    object vehicle, mapping routeInfo, string requestId, string eventType,
    string order, int round, int enemyStrength, mapping rollOverrides)
{
    mapping ret = ([]);

    if (objectp(user) && objectp(vehicle) && mappingp(routeInfo) &&
        stringp(routeInfo["type"]) &&
        intp(routeInfo["danger"]) && routeInfo["danger"] >= 0 &&
        stringp(requestId) && sizeof(requestId) &&
        intp(round) && round > 0 && intp(enemyStrength) &&
        enemyStrength > 0 && stringp(order) &&
        member(({ "engage", "guard", "retreat" }), order) >= 0)
    {
        mapping result = resolveEncounterRound(user, vehicle, routeInfo,
            order, round, enemyStrength, rollOverrides);
        int saved = call_other(this_object(),
            "commitJourneyEncounterResult", user, requestId, eventType,
            order, result);
        int applied = saved == 1 ?
            call_other(this_object(), "applyJourneyEncounterResult", user,
                requestId) : 0;

        ret = ([
            "saved": saved,
            "applied": applied,
            "result": result,
            "journey": applied == 2 ?
                call_other(this_object(), "getPendingJourney", user) : ([])
        ]);
    }

    return ret;
}
