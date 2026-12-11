//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;
private object Vehicle;
private mapping RouteInfo;
private string Destination;
private string EventType;
private string JourneyId;
private int EventDamage;
private int EventLoot;
private int EventBribeCost;
private int eventDataGenerated;
private int eventResolved;
private int eventResultRecorded;
private int shouldContinueJourney;
private int EncounterRound = 1;
private int RemainingEnemyStrength;
private mapping encounterRollOverrides = ([]);

/////////////////////////////////////////////////////////////////////////////
public nomask void setVehicle(object vehicle)
{
    Vehicle = vehicle;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setRouteInfo(mapping info)
{
    RouteInfo = info;
    if (mappingp(RouteInfo) && intp(RouteInfo["danger"]))
    {
        RemainingEnemyStrength = 3 + RouteInfo["danger"] / 40;
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setDestination(string dest)
{
    Destination = dest;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setJourneyId(string journeyId)
{
    JourneyId = journeyId;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setJourneyEncounterProgress(mapping journey)
{
    if (mappingp(journey) && intp(journey["encounter round"]) &&
        journey["encounter round"] > 0)
    {
        EncounterRound = journey["encounter round"];
    }
    if (mappingp(journey) && intp(journey["enemy strength"]) &&
        journey["enemy strength"] > 0)
    {
        RemainingEnemyStrength = journey["enemy strength"];
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setJourneyEventData(mapping eventData)
{
    if (mappingp(eventData) &&
        member(({ "pirates", "bandits", "storm", "merchant", "flotsam" }),
            eventData["type"]) >= 0 &&
        intp(eventData["damage"]) && eventData["damage"] >= 0 &&
        intp(eventData["loot"]) && eventData["loot"] >= 0 &&
        intp(eventData["bribe cost"]) &&
        eventData["bribe cost"] >= 0)
    {
        EventType = eventData["type"];
        EventDamage = eventData["damage"];
        EventLoot = eventData["loot"];
        EventBribeCost = eventData["bribe cost"];
        eventDataGenerated = 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private string rollEvent()
{
    int roll = random(100);
    string routeType = RouteInfo["type"];

    if (routeType == "maritime")
    {
        if (roll < 40) { return "pirates"; }
        if (roll < 70) { return "storm"; }
        if (roll < 85) { return "merchant"; }
        return "flotsam";
    }
    else if (routeType == "river")
    {
        if (roll < 30) { return "bandits"; }
        if (roll < 55) { return "storm"; }
        if (roll < 80) { return "merchant"; }
        return "flotsam";
    }

    if (roll < 45) { return "bandits"; }
    if (roll < 65) { return "storm"; }
    if (roll < 85) { return "merchant"; }
    return "flotsam";
}

/////////////////////////////////////////////////////////////////////////////
private nomask int encounterRoll(string rollName, int range)
{
    int ret = random(range);
    if (mappingp(encounterRollOverrides) &&
        member(encounterRollOverrides, rollName) &&
        intp(encounterRollOverrides[rollName]) &&
        encounterRollOverrides[rollName] >= 0 &&
        encounterRollOverrides[rollName] < range)
    {
        ret = encounterRollOverrides[rollName];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string getEventDescription()
{
    string desc = "";
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();

    switch(EventType)
    {
        case "pirates":
        {
            desc = configDict->decorate(
                "Sails on the horizon! Pirates bear down on your vessel, "
                "weapons drawn and hungry for plunder. You must decide "
                "quickly how to respond.",
                "failure", "selector", colorConfig);
            break;
        }
        case "bandits":
        {
            desc = configDict->decorate(
                "Riders emerge from the treeline, blocking the road ahead. "
                "Bandits, armed and bold, demand tribute or blood.",
                "failure", "selector", colorConfig);
            break;
        }
        case "storm":
        {
            string stormType = (RouteInfo["type"] == "maritime") ?
                "A violent squall" : "A fierce storm";

            desc = configDict->decorate(
                sprintf("%s blocks the route ahead. Wind and rain "
                    "batter your %s; you must decide whether to press on.",
                    stormType,
                    Vehicle->getBlueprint()["display name"]),
                "warning", "selector", colorConfig);
            break;
        }
        case "merchant":
        {
            desc = configDict->decorate(
                "You encounter a friendly merchant caravan heading "
                "the opposite direction. They offer to trade goods "
                "at a fair price.",
                "success", "quests", colorConfig);
            break;
        }
        case "flotsam":
        {
            string findType = (RouteInfo["type"] == "maritime") ?
                "Floating debris contains salvageable goods" :
                "An abandoned cart by the roadside holds valuables";

            desc = configDict->decorate(
                sprintf("%s lies beside the route.",
                    findType),
                "success", "quests", colorConfig);
            break;
        }
    }
    return desc;
}

/////////////////////////////////////////////////////////////////////////////
private void prepareEventData()
{
    if (!stringp(EventType) || !sizeof(EventType))
    {
        EventType = rollEvent();
    }

    if (!eventDataGenerated)
    {
        if (EventType == "storm")
        {
            int damage = 2 + random(RouteInfo["danger"] / 5);
            int protection = Vehicle->getTradeProtection();
            EventDamage = (damage > protection) ?
                (damage - protection) : 1;
        }
        else if (EventType == "flotsam")
        {
            EventLoot = 50 + random(150);
        }
        if (EventType == "pirates" || EventType == "bandits")
        {
            EventBribeCost = 100 + random(200) +
                (RouteInfo["danger"] * 5);
        }
        eventDataGenerated = 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getJourneyEventData()
{
    prepareEventData();
    return ([
        "type": EventType,
        "damage": EventDamage,
        "loot": EventLoot,
        "bribe cost": EventBribeCost
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 0;
    SuppressColon = 1;
    Description = "Travel Event";
    Type = "Event";
    Data = ([]);
    eventResolved = 0;
    eventResultRecorded = 0;
    shouldContinueJourney = 0;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    prepareEventData();

    Data = ([]);
    int counter = 1;

    string eventDesc = getEventDescription();

    Description = "Travel Event:\n" + eventDesc;
    if (EventType == "pirates" || EventType == "bandits")
    {
        Description += sprintf("\nCombat round %d. Enemy strength: %d.\n",
            EncounterRound, RemainingEnemyStrength);
    }

    if (EventType == "pirates" || EventType == "bandits")
    {
        string enemyLabel = (EventType == "pirates") ? "pirates" : "bandits";

        Data[to_string(counter++)] = ([
            "name": sprintf("Engage the %s", enemyLabel),
            "type": "engage",
            "description": sprintf("Fight this round against the %s. "
                "Vehicle weapons can reduce incoming damage and weaken "
                "the enemy force.",
                enemyLabel),
            "canShow": 1
        ]);
        Data[to_string(counter++)] = ([
            "name": sprintf("Guard against the %s", enemyLabel),
            "type": "guard",
            "description": sprintf("Brace for the attack to reduce "
                "damage and weaken the %s.", enemyLabel),
            "canShow": 1
        ]);
        Data[to_string(counter++)] = ([
            "name": sprintf("Retreat from the %s", enemyLabel),
            "type": "retreat",
            "description": sprintf("Attempt to escape the %s. Faster "
                "vehicles have a better chance; a failed retreat risks "
                "damage and cargo.", enemyLabel),
            "canShow": 1
        ]);

        Data[to_string(counter++)] = ([
            "name": sprintf("Bribe the %s (%d gold)", enemyLabel,
                EventBribeCost),
            "type": "bribe",
            "cost": EventBribeCost,
            "description": sprintf("Pay %d gold to pass safely.",
                EventBribeCost),
            "canShow": (getService("trading")->getTradingCash(User) >=
                EventBribeCost)
        ]);
    }
    else
    {
        Data[to_string(counter++)] = ([
            "name": "Continue Journey",
            "type": "continue",
            "description": "Press onward to your destination.",
            "canShow": 1
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resolveEncounterOrder(string order)
{
    int ret = 0;
    int applied = 0;
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();
    int danger = RouteInfo["danger"];
    int structure = Vehicle->getCurrentStructure();
    int enemyPowerRoll = encounterRoll("enemy power",
        (danger / 3) + 1);
    int damage = 0;
    int continues = 0;
    int cargoLost = 0;
    int enemyStrengthAfter = RemainingEnemyStrength;
    string cargoItem = "";
    string outcome = "";
    mapping rolls = ([ "enemy power": enemyPowerRoll ]);
    mapping cargo = Vehicle->getCargo();
    mapping result = ([]);

    if (order == "engage")
    {
        int attackRoll = encounterRoll("attack", 5);
        int enemyDefenseRoll = encounterRoll("enemy defense",
            (danger / 5) + 1);
        int attack = Vehicle->getWeaponPower() + attackRoll;
        int enemyDefense = 1 + enemyDefenseRoll;
        int enemyPower = 3 + enemyPowerRoll;
        int damageReduction = (attack > enemyDefense) ? 1 : 0;
        int enemyDamage = attack - enemyDefense;
        if (enemyDamage < 1)
        {
            enemyDamage = 1;
        }
        enemyStrengthAfter -= enemyDamage;
        if (enemyStrengthAfter < 0)
        {
            enemyStrengthAfter = 0;
        }
        rolls["attack"] = attackRoll;
        rolls["enemy defense"] = enemyDefenseRoll;
        damage = enemyPower - Vehicle->getDefense() - damageReduction;
        if (damage < 1)
        {
            damage = 1;
        }
        outcome = enemyStrengthAfter ? "engaged" : "victory";
        continues = 1;
    }
    else if (order == "guard")
    {
        int enemyPower = 3 + enemyPowerRoll;
        int guardBonus = 3;
        enemyStrengthAfter--;
        if (enemyStrengthAfter < 0)
        {
            enemyStrengthAfter = 0;
        }
        rolls["guard bonus"] = guardBonus;
        damage = enemyPower - Vehicle->getDefense() - guardBonus;
        if (damage < 0)
        {
            damage = 0;
        }
        outcome = enemyStrengthAfter ? "guarded" : "victory";
        continues = 1;
    }
    else if (order == "retreat")
    {
        int fleeChance = 30 + (Vehicle->getSpeed() * 10);
        int fleeRoll = encounterRoll("retreat", 100);
        if (fleeChance > 95)
        {
            fleeChance = 95;
        }
        rolls["retreat"] = fleeRoll;
        if (fleeRoll < fleeChance)
        {
            outcome = "escaped";
            continues = 1;
        }
        else
        {
            int damageRoll = encounterRoll("retreat damage",
                (danger / 5) + 1);
            int protection = Vehicle->getTradeProtection();
            damage = 1 + damageRoll - protection;
            if (damage < 1)
            {
                damage = 1;
            }
            rolls["retreat damage"] = damageRoll;
            if (sizeof(cargo))
            {
                string *items = m_indices(cargo);
                int cargoIndex = encounterRoll("cargo index",
                    sizeof(items));
                cargoItem = items[cargoIndex];
                int quantity = cargo[cargoItem];
                int cargoRoll = encounterRoll("cargo loss",
                    (quantity / 2) + 1);
                cargoLost = 1 + cargoRoll;
                if (cargoLost > quantity)
                {
                    cargoLost = quantity;
                }
                rolls["cargo index"] = cargoIndex;
                rolls["cargo loss"] = cargoRoll;
            }
            outcome = "retreat failed";
        }
    }

    if (damage > structure)
    {
        damage = structure;
    }
    if (damage >= structure)
    {
        outcome = "destroyed";
        continues = 0;
    }

    result = ([
        "order": order,
        "rolls": rolls,
        "damage": damage,
        "structure after": structure - damage,
        "cargo item": cargoItem,
        "cargo after": sizeof(cargoItem) ?
            Vehicle->getCargoQuantity(cargoItem) - cargoLost : 0,
        "continues": continues,
        "outcome": outcome,
        "round": EncounterRound,
        "enemy strength before": RemainingEnemyStrength,
        "enemy strength after": enemyStrengthAfter,
        "loot": 0
    ]);

    int saved = stringp(JourneyId) && sizeof(JourneyId) ?
        getService("travel")->commitJourneyEncounterResult(User, JourneyId,
            EventType, order, result) : 0;

    if (saved == 1)
    {
        eventResultRecorded = 1;
        applied = getService("travel")->applyJourneyEncounterResult(User,
            JourneyId);
        shouldContinueJourney = continues;
        string description = "";
        string resultType = "warning";
        if (applied == 2)
        {
            mapping journey =
                getService("travel")->getPendingJourney(User);
            EncounterRound = journey["encounter round"];
            RemainingEnemyStrength = journey["enemy strength"];
            description = sprintf("You survive round %d. The attackers "
                "still have strength %d.",
                EncounterRound - 1, RemainingEnemyStrength);
            tell_object(User, configDict->decorate(description, "warning",
                "selector", colorConfig) + "\n");
            setUpUserForSelection();
            ret = 0;
        }
        else if (outcome == "escaped")
        {
            description = "You escape the attackers without injury.";
            resultType = "success";
        }
        else if (outcome == "destroyed")
        {
            description = sprintf("Your %s is destroyed; the journey "
                "cannot continue.",
                Vehicle->getBlueprint()["display name"]);
            resultType = "failure";
        }
        else if (outcome == "victory")
        {
            description = sprintf("After %d rounds, you drive off the "
                "attackers. Your vehicle takes %d damage.",
                EncounterRound, damage);
            resultType = "success";
        }
        else if (order == "engage")
        {
            description = sprintf("You engage the attackers, take %d "
                "damage, and weaken their force. Choose your next order.",
                damage);
            resultType = "success";
        }
        else if (order == "guard")
        {
            description = sprintf("You guard against the attack and "
                "take %d damage. Choose your next order.", damage);
            resultType = "success";
        }
        else
        {
            description = sprintf("Your retreat fails. You take %d "
                "damage%s, and the journey ends here.",
                damage,
                cargoLost > 0 ?
                    sprintf(" and lose %d units of cargo", cargoLost) :
                    "");
        }
        if (applied != 2)
        {
            tell_object(User, configDict->decorate(description, resultType,
                "selector", colorConfig) + "\n");
            if (applied <= 0)
            {
                tell_object(User, "The encounter result is saved and will "
                    "be reconciled when the journey resumes.\n");
            }
            if (order != "bribe" && order != "continue")
            {
                catch(User->notifyCustomEvent(
                    "onVehicleEncounterResolved"); nolog);
            }
            ret = 1;
        }
    }
    else if (saved == -1)
    {
        tell_object(User, configDict->decorate(
            "The order could not be saved, so no effects were applied. "
            "Please choose an order again.",
            "failure", "selector", colorConfig) + "\n");
    }
    else
    {
        tell_object(User, configDict->decorate(
            "This encounter is no longer active. No order was applied.",
            "failure", "selector", colorConfig) + "\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resolveBribe(int cost)
{
    int ret = 0;
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();

    if (intp(cost) && cost > 0 &&
        getService("trading")->getTradingCash(User) >= cost)
    {
        User->addCash(-cost);
        shouldContinueJourney = 1;
        tell_object(User, configDict->decorate(
            sprintf("You hand over %d gold. The attackers nod and "
                "let you pass without further trouble.", cost),
            "description", "selector", colorConfig) + "\n");
        ret = 1;
    }
    else
    {
        tell_object(User, configDict->decorate(
            "You can no longer afford the bribe. Choose another response.",
            "failure", "selector", colorConfig) + "\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void resolveContinuation()
{
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();

    if (EventType == "storm")
    {
        Vehicle->takeDamage(EventDamage);
        shouldContinueJourney = !Vehicle->isDestroyed();
        tell_object(User, configDict->decorate(
            sprintf("You press onward and suffer %d structural damage%s.",
                EventDamage,
                Vehicle->isDestroyed() ?
                    " - your vehicle is wrecked!" : ""),
            Vehicle->isDestroyed() ? "failure" : "warning",
            "selector", colorConfig) + "\n");
    }
    else if (EventType == "flotsam")
    {
        User->addCash(EventLoot);
        shouldContinueJourney = 1;
        tell_object(User, configDict->decorate(
            sprintf("You recover goods worth %d gold.", EventLoot),
            "success", "quests", colorConfig) + "\n");
    }
    else
    {
        shouldContinueJourney = 1;
        tell_object(User, configDict->decorate(
            sprintf("You arrive at %s after %d days of travel.",
                capitalize(Destination), RouteInfo["days"]),
            "success", "quests", colorConfig) + "\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int journeyContinues()
{
    return shouldContinueJourney;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setEventTypeForTesting(string eventType)
{
    if (member(({ "pirates", "bandits", "storm", "merchant", "flotsam" }),
        eventType) >= 0)
    {
        EventType = eventType;
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setEncounterRollsForTesting(mapping rolls)
{
    encounterRollOverrides = mappingp(rolls) ? rolls + ([]) : ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (eventResolved)
    {
        ret = 1;
    }
    else if (User && Data[selection]["canShow"])
    {
        string type = Data[selection]["type"];

        switch(type)
        {
            case "engage":
            {
                ret = resolveEncounterOrder("engage");
                break;
            }
            case "guard":
            {
                ret = resolveEncounterOrder("guard");
                break;
            }
            case "retreat":
            {
                ret = resolveEncounterOrder("retreat");
                break;
            }
            case "bribe":
            {
                ret = resolveBribe(Data[selection]["cost"]);
                break;
            }
            case "continue":
            {
                resolveContinuation();
                ret = 1;
                break;
            }
        }
        if (ret == 1)
        {
            eventResolved = 1;
            if (!eventResultRecorded && stringp(JourneyId) &&
                sizeof(JourneyId))
            {
                int saved = getService("travel")->recordJourneyEventResult(
                    User, JourneyId, shouldContinueJourney);
                if (saved == -1)
                {
                    tell_object(User, "The encounter resolved, but its "
                        "travel record could not be saved. Stay connected "
                        "and contact an administrator before retrying.\n");
                }
                else if (!saved)
                {
                    tell_object(User, "The encounter resolved, but its "
                        "travel record no longer matches this journey.\n");
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    caller->cleanUp();
    notifySynchronous("onSelectorCompleted");
}

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    string displayType = Data[choice]["canShow"] ?
        "choice enabled" : "choice disabled";

    return sprintf("    [%s]%s - %s%s",
        configuration->decorate("%s", "number", "selector",
            colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-35s", displayType, "selector",
            colorConfiguration),
        displayDetails(choice));
}
