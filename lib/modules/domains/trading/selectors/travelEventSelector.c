//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;
private object Vehicle;
private object EncounterUser;
private mapping RouteInfo;
private mapping JourneyEventData = ([]);
private mapping EncounterCooldowns;
private string Destination;
private string EventType;
private string EventProvider;
private string EventFaction;
private string JourneyId;
private string HoldingFleetDispatchId;
private int EventDamage;
private int EventLoot;
private int EventBribeCost;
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
public nomask void setEncounterUser(object user)
{
    EncounterUser = user;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setEncounterCooldowns(mapping cooldowns)
{
    EncounterCooldowns = mappingp(cooldowns) ? cooldowns + ([]) : 0;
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
public nomask void setHoldingFleetDispatchId(string requestId)
{
    HoldingFleetDispatchId = requestId;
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
public nomask int setJourneyEventData(mapping eventData)
{
    int ret = getService("travel")->validTravelEventForRoute(RouteInfo,
        eventData);

    if (ret)
    {
        JourneyEventData = eventData + ([]);
        EventType = eventData["type"];
        EventDamage = eventData["damage"];
        EventLoot = eventData["loot"];
        EventBribeCost = eventData["bribe cost"];
        EventProvider = eventData["provider"];
        EventFaction = eventData["faction path"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string encounterLabel()
{
    string ret = EventType == "pirates" ? "pirates" : "bandits";
    if (EventProvider == "faction patrol" &&
        stringp(EventFaction) && sizeof(EventFaction))
    {
        object faction = getService("factions")->factionObject(EventFaction);
        ret = objectp(faction) ?
            faction->name() : "faction patrol";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string factionPatrolReputationMessage(int resolved, mapping result)
{
    string ret = "";
    mapping outcomes = JourneyEventData["reputation outcomes"];

    if (EventProvider == "faction patrol" && mappingp(outcomes))
    {
        if (resolved && mappingp(result))
        {
            object travelService = getService("travel");
            string outcome = travelService->
                factionPatrolReputationOutcome(result);
            int delta = intp(outcomes[outcome]) ? outcomes[outcome] : 0;
            if (outcome == "escape" && !intp(outcomes[outcome]))
            {
                delta = intp(outcomes["retreat"]) ?
                    outcomes["retreat"] : 0;
            }

            if (sizeof(outcome) && delta)
            {
                string verb = delta > 0 ? "improves" : "reduces";
                int amount = delta > 0 ? delta : -delta;

                ret = sprintf("Your %s %s your standing with %s by %d "
                    "reputation.", outcome, verb, encounterLabel(), amount);
            }
        }
        else
        {
            string *entries = ({});
            string *outcomeNames = ({ "victory", "defeat", "escape",
                "surrender" });

            foreach (string outcome in outcomeNames)
            {
                if (intp(outcomes[outcome]) && outcomes[outcome] != 0)
                {
                    string sign = outcomes[outcome] > 0 ? "+" : "";
                    entries += ({ sprintf("%s %s%d", outcome, sign,
                        outcomes[outcome]) });
                }
            }
            if (sizeof(entries))
            {
                ret = sprintf("Reputation with %s: %s.",
                    encounterLabel(), implode(entries, "; "));
            }
        }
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
            string pirateDescription =
                EventProvider == "faction patrol" ?
                sprintf("A patrol from %s moves to intercept your vessel. "
                    "You must decide quickly how to respond.",
                    encounterLabel()) :
                "Sails on the horizon! Pirates bear down on your vessel, "
                "weapons drawn and hungry for plunder. You must decide "
                "quickly how to respond.";
            desc = configDict->decorate(pirateDescription,
                "failure", "selector", colorConfig);
            break;
        }
        case "bandits":
        {
            string banditDescription =
                EventProvider == "faction patrol" ?
                sprintf("A patrol from %s blocks the road ahead. You must "
                    "decide quickly how to respond.", encounterLabel()) :
                "Riders emerge from the treeline, blocking the road ahead. "
                "Bandits, armed and bold, demand tribute or blood.";
            desc = configDict->decorate(banditDescription,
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
                "A friendly merchant caravan passes in the opposite "
                "direction. No cargo or money changes hands.",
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
        case "none":
        {
            desc = configDict->decorate(
                "The route is quiet. No encounter interrupts your journey.",
                "description", "quests", colorConfig);
            break;
        }
    }
    string reputationMessage = factionPatrolReputationMessage(0, 0);
    if (sizeof(reputationMessage))
    {
        desc += "\n" + configDict->decorate(reputationMessage,
            "success", "selector", colorConfig);
    }
    return desc;
}

/////////////////////////////////////////////////////////////////////////////
private void prepareEventData()
{
    if (!stringp(EventType) || !sizeof(EventType))
    {
        mapping eventData = getService("travel")->selectJourneyEventData(
            EncounterUser, RouteInfo, Vehicle, "", encounterRollOverrides,
            EncounterCooldowns);
        setJourneyEventData(eventData);
    }
    else if (!sizeof(JourneyEventData))
    {
        mapping eventData = getService("travel")->
            selectJourneyEventData(EncounterUser, RouteInfo, Vehicle,
                EventType, encounterRollOverrides, EncounterCooldowns);
        setJourneyEventData(eventData);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getJourneyEventData()
{
    prepareEventData();
    return JourneyEventData + ([]);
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
        string enemyLabel = encounterLabel();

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
        if (!sizeof(HoldingFleetDispatchId))
        {
            mapping surrender = getService("travel")->
                getTravelEncounterSurrenderCargo(User, Vehicle, JourneyId);
            if (mappingp(surrender) && sizeof(surrender))
            {
                Data[to_string(counter++)] = ([
                    "name": sprintf("Surrender 1 unit of %s",
                        surrender["item"]),
                    "type": "surrender",
                    "description": sprintf("Give the attackers one unit "
                        "of %s to end the encounter and continue. Cargo "
                        "reserved for active contracts or a hauling order "
                        "is protected.", surrender["item"]),
                    "canShow": 1
                ]);
            }
        }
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
private nomask mapping encounterOutcomeMessage(string order, mapping result)
{
    mapping ret = ([ "type": "warning", "description": "" ]);
    int damage = result["damage"];

    if (result["outcome"] == "escaped")
    {
        ret["description"] = "You escape the attackers without injury.";
        ret["type"] = "success";
    }
    else if (result["outcome"] == "surrendered")
    {
        ret["description"] = sprintf("You surrender one unit of %s. The "
            "attackers accept it and let your journey continue.",
            result["cargo item"]);
        ret["type"] = "warning";
    }
    else if (result["outcome"] == "destroyed")
    {
        ret["description"] = sprintf("Your %s is destroyed; the journey "
            "cannot continue.", Vehicle->getBlueprint()["display name"]);
        ret["type"] = "failure";
    }
    else if (result["outcome"] == "victory")
    {
        ret["description"] = sprintf("After %d rounds, you drive off the "
            "attackers. Your vehicle takes %d damage.",
            EncounterRound, damage);
        ret["type"] = "success";
    }
    else if (order == "engage")
    {
        ret["description"] = sprintf("You engage the attackers, take %d "
            "damage, and weaken their force. Choose your next order.",
            damage);
        ret["type"] = "success";
    }
    else if (order == "guard")
    {
        ret["description"] = sprintf("You guard against the attack and "
            "take %d damage. Choose your next order.", damage);
        ret["type"] = "success";
    }
    else
    {
        ret["description"] = sprintf("Your retreat fails. You take %d "
            "damage%s, and the journey ends here.", damage,
            result["cargo lost"] > 0 ?
                sprintf(" and lose %d units of cargo",
                    result["cargo lost"]) : "");
    }
    string reputationMessage =
        factionPatrolReputationMessage(1, result);
    if (sizeof(reputationMessage))
    {
        ret["description"] += " " + reputationMessage;
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int encounterCausedHullDamage()
{
    int ret = 0;
    mapping journey = getService("travel")->getPendingJourney(User);
    mapping *rounds = mappingp(journey) &&
        pointerp(journey["encounter rounds"]) ?
        journey["encounter rounds"] : ({});

    if (objectp(Vehicle) && sizeof(rounds))
    {
        mapping firstRound = rounds[0];
        int initialStructure = firstRound["structure after"] +
            firstRound["damage"];
        int resultingStructure = initialStructure;
        foreach (mapping round in rounds)
        {
            if (intp(round["damage"]) && round["damage"] > 0)
            {
                resultingStructure -= round["damage"];
            }
        }
        ret = resultingStructure > 0 &&
            resultingStructure < initialStructure;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int presentEncounterResult(string order, mapping result,
    int applied, mapping journey)
{
    int ret = 1;
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();

    if (applied == 2)
    {
        EncounterRound = journey["encounter round"];
        RemainingEnemyStrength = journey["enemy strength"];
        string description = sprintf("You survive round %d. The attackers "
            "still have strength %d.",
            EncounterRound - 1, RemainingEnemyStrength);
        tell_object(User, configDict->decorate(description, "warning",
            "selector", colorConfig) + "\n");
        setUpUserForSelection();
        ret = 0;
    }
    else
    {
        mapping message = encounterOutcomeMessage(order, result);
        tell_object(User, configDict->decorate(message["description"],
            message["type"], "selector", colorConfig) + "\n");
        if (applied <= 0)
        {
            tell_object(User, "The encounter result is saved and will be "
                "reconciled when the journey resumes.\n");
        }
        if (!sizeof(HoldingFleetDispatchId))
        {
            string eventName = "onVehicleEncounterResolvedWithoutRepair";
            if (encounterCausedHullDamage())
            {
                eventName = "onVehicleEncounterNeedsRepair";
            }
            catch(User->notifyCustomEvent(eventName); nolog);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resolveEncounterOrder(string order)
{
    int ret = 0;
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();
    mapping resolution = sizeof(HoldingFleetDispatchId) ?
        getService("holdingFleetDispatch")->
            resolveHoldingFleetDispatchCombat(User,
                HoldingFleetDispatchId, EncounterRound, order) :
        getService("travel")->resolveJourneyEncounterOrder(User, Vehicle,
            RouteInfo, JourneyId, EventType, order, EncounterRound,
            RemainingEnemyStrength, encounterRollOverrides);
    int saved = sizeof(HoldingFleetDispatchId) ?
        (resolution["success"] ? 1 : 0) : resolution["saved"];
    int applied = resolution["applied"];
    mapping progress = sizeof(HoldingFleetDispatchId) ?
        resolution["dispatch"] : resolution["journey"];

    if (saved == 1)
    {
        eventResultRecorded = 1;
        shouldContinueJourney = resolution["result"]["continues"];
        ret = presentEncounterResult(order, resolution["result"],
            applied, progress);
    }
    else
    {
        string message = saved == -1 ?
            "The order could not be saved, so no effects were applied. "
            "Please choose an order again." :
            "This encounter is no longer active. No order was applied.";
        tell_object(User, configDict->decorate(message, "failure",
            "selector", colorConfig) + "\n");
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int resolveBribe(int cost)
{
    int ret = 0;
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();

    if (sizeof(HoldingFleetDispatchId))
    {
        mapping result = getService("holdingFleetDispatch")->
            resolveHoldingFleetDispatchEvent(User,
                HoldingFleetDispatchId, "bribe");
        if (result["success"])
        {
            eventResultRecorded = 1;
            shouldContinueJourney = result["continues"];
            tell_object(User, configDict->decorate(
                sprintf("You pay %d gold; the delegated vehicle continues "
                    "its route.", cost),
                "success", "selector", colorConfig) + "\n");
            ret = 1;
        }
        else
        {
            tell_object(User, configDict->decorate(result["reason"],
                "failure", "selector", colorConfig) + "\n");
        }
    }
    else if (intp(cost) && cost > 0 &&
        getService("trading")->getTradingCash(User) >= cost)
    {
        int saved = getService("travel")->recordJourneyEventResult(
            User, JourneyId, 1, 0 - cost, 0);
        if (saved == 1)
        {
            eventResultRecorded = 1;
            shouldContinueJourney = 1;
            tell_object(User, configDict->decorate(
                sprintf("You hand over %d gold. The attackers nod and "
                    "let you pass without further trouble.", cost),
                "description", "selector", colorConfig) + "\n");
            ret = 1;
        }
        else
        {
            string message = saved == -1 ?
                "The bribe could not be saved, so no gold was taken. "
                "Choose an order again." :
                "This encounter is no longer active. No gold was taken.";
            tell_object(User, configDict->decorate(message, "failure",
                "selector", colorConfig) + "\n");
        }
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
private nomask int resolveContinuation()
{
    int ret = 0;
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();

    if (sizeof(HoldingFleetDispatchId))
    {
        mapping result = getService("holdingFleetDispatch")->
            resolveHoldingFleetDispatchEvent(User,
                HoldingFleetDispatchId, "continue");
        if (result["success"])
        {
            eventResultRecorded = 1;
            shouldContinueJourney = result["continues"];
            ret = 1;
            if (EventType == "storm")
            {
                tell_object(User, configDict->decorate(
                    sprintf("The delegated vehicle presses onward after "
                        "taking %d structural damage.",
                        EventDamage),
                    result["continues"] ? "warning" : "failure",
                    "selector", colorConfig) + "\n");
            }
            else if (EventType == "flotsam")
            {
                tell_object(User, configDict->decorate(
                    sprintf("The delegated vehicle recovers goods worth "
                        "%d gold.", EventLoot),
                    "success", "quests", colorConfig) + "\n");
            }
            else
            {
                tell_object(User, configDict->decorate(
                    "The delegated vehicle continues its route.",
                    "success", "quests", colorConfig) + "\n");
            }
        }
        else
        {
            tell_object(User, configDict->decorate(result["reason"],
                "failure", "selector", colorConfig) + "\n");
        }
    }
    else
    {
        int structureBefore = Vehicle->getCurrentStructure();
        int cashDelta = EventType == "flotsam" ? EventLoot : 0;
        int vehicleDamage = EventType == "storm" ? EventDamage : 0;
        int continues = EventType == "storm" &&
            structureBefore <= vehicleDamage ? 0 : 1;
        int saved = getService("travel")->recordJourneyEventResult(User,
            JourneyId, continues, cashDelta, vehicleDamage);

        if (saved == 1)
        {
            eventResultRecorded = 1;
            shouldContinueJourney = continues;
            ret = 1;
            if (EventType == "storm")
            {
                int damage = structureBefore -
                    Vehicle->getCurrentStructure();
                tell_object(User, configDict->decorate(
                    sprintf("You press onward and suffer %d structural "
                        "damage%s.", damage,
                        Vehicle->isDestroyed() ?
                            " - your vehicle is wrecked!" : ""),
                    Vehicle->isDestroyed() ? "failure" : "warning",
                    "selector", colorConfig) + "\n");
            }
            else if (EventType == "flotsam")
            {
                tell_object(User, configDict->decorate(
                    sprintf("You recover goods worth %d gold.", EventLoot),
                    "success", "quests", colorConfig) + "\n");
            }
            else
            {
                tell_object(User, configDict->decorate(
                    sprintf("You arrive at %s after %d days of travel.",
                        capitalize(Destination), RouteInfo["days"]),
                    "success", "quests", colorConfig) + "\n");
            }
        }
        else
        {
            tell_object(User, configDict->decorate(
                "The event could not be saved, so no effects were applied. "
                "Choose again.",
                "failure", "selector", colorConfig) + "\n");
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int journeyContinues()
{
    return shouldContinueJourney;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setEventTypeForTesting(string eventType)
{
    if (member(({ "pirates", "bandits", "storm", "merchant", "flotsam",
        "none", "faction patrol" }), eventType) >= 0)
    {
        EventType = eventType;
        JourneyEventData = ([]);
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
            case "surrender":
            {
                ret = resolveEncounterOrder("surrender");
                break;
            }
            case "bribe":
            {
                ret = resolveBribe(Data[selection]["cost"]);
                break;
            }
            case "continue":
            {
                ret = resolveContinuation();
                break;
            }
        }
        if (ret == 1)
        {
            eventResolved = 1;
            if (!eventResultRecorded &&
                !sizeof(HoldingFleetDispatchId) && stringp(JourneyId) &&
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
