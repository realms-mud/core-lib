//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask mapping encounterProfiles()
{
    return ([
        "maritime": ([
            "pirates": 30,
            "storm": 25,
            "merchant": 15,
            "flotsam": 15,
            "none": 15,
            "no combat adjustment": ([
                "storm": 10,
                "merchant": 10,
                "flotsam": 10
            ])
        ]),
        "river": ([
            "bandits": 20,
            "storm": 20,
            "merchant": 20,
            "flotsam": 20,
            "none": 20,
            "no combat adjustment": ([
                "storm": 5,
                "merchant": 5,
                "flotsam": 10
            ])
        ]),
        "land": ([
            "bandits": 30,
            "storm": 20,
            "merchant": 15,
            "flotsam": 15,
            "none": 20,
            "no combat adjustment": ([
                "storm": 10,
                "merchant": 10,
                "flotsam": 10
            ])
        ]),
        "overland": ([
            "bandits": 30,
            "storm": 20,
            "merchant": 15,
            "flotsam": 15,
            "none": 20,
            "no combat adjustment": ([
                "storm": 10,
                "merchant": 10,
                "flotsam": 10
            ])
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping encounterDefinitions()
{
    return ([
        "pirates": ([
            "provider": "pirate crew",
            "opponent provider": "/lib/modules/factions/pirates.c",
            "cooldown key": "travel-event:pirates",
            "cooldown minutes": 1440,
            "objective": "survive the encounter and continue the route",
            "outcome policy": "vehicle combat",
            "peaceful options": ({ "bribe", "retreat" })
        ]),
        "bandits": ([
            "provider": "outlaw band",
            "opponent provider": "/lib/modules/factions/brigands.c",
            "cooldown key": "travel-event:bandits",
            "cooldown minutes": 1440,
            "objective": "survive the encounter and continue the route",
            "outcome policy": "vehicle combat",
            "peaceful options": ({ "bribe", "retreat" })
        ]),
        "faction patrol": ([
            "provider": "faction patrol",
            "cooldown minutes": 1440,
            "objective": "resolve the patrol encounter and continue "
                "the route",
            "outcome policy": "vehicle combat",
            "reputation outcomes": ([
                "victory": 5,
                "defeat": -5,
                "escape": -1,
                "surrender": -1
            ]),
            "peaceful options": ({ "bribe", "retreat" })
        ]),
        "storm": ([
            "provider": "weather",
            "cooldown key": "travel-event:storm",
            "cooldown minutes": 360,
            "objective": "reach the destination with a serviceable vehicle",
            "outcome policy": "vehicle damage",
            "peaceful options": ({ "continue" })
        ]),
        "merchant": ([
            "provider": "passing merchant",
            "cooldown key": "travel-event:merchant",
            "cooldown minutes": 360,
            "objective": "continue the route",
            "outcome policy": "no settlement",
            "peaceful options": ({ "continue" })
        ]),
        "flotsam": ([
            "provider": "abandoned goods",
            "cooldown key": "travel-event:flotsam",
            "cooldown minutes": 360,
            "objective": "continue the route with recovered value",
            "outcome policy": "cash salvage",
            "peaceful options": ({ "continue" })
        ]),
        "none": ([
            "provider": "quiet route",
            "cooldown key": "",
            "cooldown minutes": 0,
            "objective": "continue the route",
            "outcome policy": "no effect",
            "peaceful options": ({ "continue" })
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int combatPresenceConfigured(mapping routeInfo)
{
    return mappingp(routeInfo) &&
        member(m_indices(routeInfo), "combat events configured") >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int combatEventPresent(mapping routeInfo, string eventType)
{
    int ret = !combatPresenceConfigured(routeInfo);

    if (!ret && mappingp(routeInfo))
    {
        string presenceKey = eventType == "pirates" ?
            "pirates present" : "bandits present";
        ret = routeInfo["combat events configured"] == 1 &&
            intp(routeInfo[presenceKey]) &&
            routeInfo[presenceKey] == 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string factionDispositionForUser(object user,
    string factionPath)
{
    string ret = "";
    object factionService = 0;

    if (objectp(user) &&
        function_exists("factionDispositionToward", user))
    {
        factionService = user;
    }
    else if (objectp(user) && function_exists("getModule", user))
    {
        factionService = user->getModule("factions");
    }
    if (objectp(factionService) &&
        function_exists("factionDispositionToward", factionService))
    {
        ret = factionService->factionDispositionToward(factionPath);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string eligibleFactionPath(object user, mapping routeInfo)
{
    string ret = "";
    string faction = mappingp(routeInfo) ?
        routeInfo["faction patrol"] : 0;
    if (stringp(faction) && sizeof(faction))
    {
        string disposition = factionDispositionForUser(user, faction);
        if (member(({ "hostile", "enemy", "betrayed" }),
            disposition) >= 0)
        {
            ret = faction;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int eventOnCooldown(object user, string cooldownKey,
    int worldMinute, mapping cooldownsOverride)
{
    mapping cooldowns = mappingp(cooldownsOverride) ?
        cooldownsOverride :
        (objectp(user) &&
            function_exists("getTravelEncounterCooldowns", user) ?
            user->getTravelEncounterCooldowns() : ([]));
    int ret = stringp(cooldownKey) && sizeof(cooldownKey) &&
        mappingp(cooldowns) &&
        intp(cooldowns[cooldownKey]) &&
        cooldowns[cooldownKey] > worldMinute;

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping eventCandidate(string eventType, int weight,
    mapping definitions, string factionPath, string disposition,
    string factionEventType)
{
    mapping ret = definitions[eventType] + ([]);
    ret["provider type"] = eventType;
    ret["type"] = eventType;
    ret["weight"] = weight;

    if (eventType == "faction patrol")
    {
        ret["type"] = factionEventType;
        ret["faction path"] = factionPath;
        ret["faction disposition"] = disposition;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping chooseEncounterCandidate(object user,
    mapping routeInfo, string requestedEvent, mapping overrides,
    mapping cooldownsOverride)
{
    mapping ret = ([]);
    mapping profiles = encounterProfiles();
    mapping definitions = encounterDefinitions();
    string routeType = mappingp(routeInfo) ? routeInfo["type"] : "";
    mapping profile = profiles[routeType];
    object environmentService = getService("environment");
    int worldMinute = objectp(environmentService) ?
        environmentService->worldMinute() : 0;
    mapping *candidates = ({});
    int factionWeight = 0;
    string factionPath = eligibleFactionPath(user, routeInfo);
    string combatType = routeType == "maritime" ?
        "pirates" : "bandits";
    string factionDisposition = sizeof(factionPath) ?
        factionDispositionForUser(user, factionPath) : "";

    if (mappingp(profile) && mappingp(routeInfo))
    {
        factionWeight = profile[combatType] > 0 ? 10 : 0;
        if (!sizeof(factionPath) ||
            !combatEventPresent(routeInfo, combatType) ||
            !mappingp(definitions["faction patrol"]) ||
            eventOnCooldown(user,
                "travel-event:faction:" + factionPath, worldMinute,
                cooldownsOverride))
        {
            factionWeight = 0;
        }

        foreach (string eventType in ({
            "pirates", "bandits", "storm", "merchant", "flotsam",
            "none" }))
        {
            int weight = profile[eventType];
            int isCombatEvent = member(({ "pirates", "bandits" }),
                eventType) >= 0;
            int isCombatPresent = isCombatEvent &&
                combatEventPresent(routeInfo, eventType);
            int allowed = !isCombatEvent || isCombatPresent;
            if (eventType == combatType && factionWeight)
            {
                weight -= factionWeight;
            }
            else if (isCombatEvent && !isCombatPresent)
            {
                weight = 0;
            }
            else if (!isCombatEvent && !isCombatPresent &&
                mappingp(profile["no combat adjustment"]) &&
                intp(profile["no combat adjustment"][eventType]))
            {
                weight += profile["no combat adjustment"][eventType];
            }
            mapping definition = definitions[eventType];
            string cooldownKey = definition["cooldown key"];

            if (allowed && weight > 0 &&
                !eventOnCooldown(user, cooldownKey, worldMinute,
                    cooldownsOverride))
            {
                candidates += ({ eventCandidate(eventType, weight,
                    definitions, "", "", eventType) });
            }
        }
        if (factionWeight)
        {
            candidates += ({ eventCandidate("faction patrol",
                factionWeight, definitions, factionPath,
                factionDisposition, combatType) });
        }
    }

    if (sizeof(requestedEvent))
    {
        foreach (mapping candidate in candidates)
        {
            if ((requestedEvent == "faction patrol" &&
                candidate["provider type"] == "faction patrol") ||
                candidate["type"] == requestedEvent)
            {
                ret = candidate;
            }
        }
        if (!sizeof(ret))
        {
            ret = eventCandidate("none", 1, definitions, "", "", "none");
        }
    }
    else if (sizeof(candidates))
    {
        int totalWeight = 0;
        foreach (mapping candidate in candidates)
        {
            totalWeight += candidate["weight"];
        }
        int roll = random(totalWeight);
        if (mappingp(overrides) &&
            intp(overrides["event selection"]) &&
            overrides["event selection"] >= 0 &&
            overrides["event selection"] < totalWeight)
        {
            roll = overrides["event selection"];
        }
        foreach (mapping candidate in candidates)
        {
            if (!sizeof(ret))
            {
                if (roll < candidate["weight"])
                {
                    ret = candidate;
                }
                else
                {
                    roll -= candidate["weight"];
                }
            }
        }
    }
    if (!sizeof(ret))
    {
        ret = eventCandidate("none", 1, definitions, "", "", "none");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping selectJourneyEventData(object user,
    mapping routeInfo, object vehicle, string requestedEvent,
    mapping overrides, mapping cooldownsOverride)
{
    mapping ret = ([]);

    if (mappingp(routeInfo) && objectp(vehicle))
    {
        mapping candidate = chooseEncounterCandidate(user, routeInfo,
            stringp(requestedEvent) ? requestedEvent : "", overrides,
            cooldownsOverride);
        string eventType = candidate["type"];
        mapping definitions = encounterDefinitions();
        mapping definition = definitions[candidate["provider type"]];
        int danger = routeInfo["danger"];
        int damage = 0;
        int loot = 0;
        int bribeCost = 0;

        if (eventType == "storm")
        {
            int damageRoll = danger > 5 ? random(danger / 5) : 0;
            damage = 2 + damageRoll - vehicle->getTradeProtection();
            if (damage < 1)
            {
                damage = 1;
            }
        }
        else if (eventType == "flotsam")
        {
            loot = 50 + random(150);
        }
        else if (eventType == "pirates" || eventType == "bandits")
        {
            bribeCost = 100 + random(200) + (danger * 5);
        }

        ret = ([
            "type": eventType,
            "provider": definition["provider"],
            "outcome policy": definition["outcome policy"],
            "objective": definition["objective"],
            "peaceful options": definition["peaceful options"] + ({}),
            "cooldown key": candidate["provider type"] == "faction patrol" ?
                "travel-event:faction:" + candidate["faction path"] :
                definition["cooldown key"],
            "cooldown minutes": definition["cooldown minutes"],
            "damage": damage,
            "loot": loot,
            "bribe cost": bribeCost
        ]);
        if (candidate["provider type"] == "faction patrol")
        {
            ret["faction path"] = candidate["faction path"];
            ret["opponent provider"] = candidate["faction path"];
            ret["faction disposition"] = candidate["faction disposition"];
            ret["reputation outcomes"] =
                definition["reputation outcomes"] + ([]);
        }
        else if (eventType == "pirates" || eventType == "bandits")
        {
            ret["opponent provider"] = definition["opponent provider"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string factionPatrolReputationOutcome(mapping result)
{
    string ret = "";

    if (mappingp(result))
    {
        switch (result["outcome"])
        {
            case "victory":
            {
                if (member(({ "engage", "guard" }), result["order"]) >= 0 &&
                    intp(result["continues"]) &&
                    result["continues"] == 1 &&
                    intp(result["enemy strength after"]) &&
                    result["enemy strength after"] == 0)
                {
                    ret = "victory";
                }
                break;
            }
            case "destroyed":
            case "retreat failed":
            {
                if (intp(result["continues"]) &&
                    result["continues"] == 0 &&
                    (result["outcome"] == "destroyed" ||
                        result["order"] == "retreat"))
                {
                    ret = "defeat";
                }
                break;
            }
            case "escaped":
            {
                if (result["order"] == "retreat" &&
                    intp(result["continues"]) &&
                    result["continues"] == 1)
                {
                    ret = "escape";
                }
                break;
            }
            case "surrendered":
            {
                if (result["order"] == "surrender" &&
                    intp(result["continues"]) &&
                    result["continues"] == 1)
                {
                    ret = "surrender";
                }
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int factionPatrolReputationDelta(mapping eventData,
    string outcome)
{
    int ret = 0;
    mapping definitions = encounterDefinitions();
    mapping definition = definitions["faction patrol"];
    mapping configuredOutcomes = mappingp(definition) ?
        definition["reputation outcomes"] : 0;
    mapping eventOutcomes = mappingp(eventData) ?
        eventData["reputation outcomes"] : 0;
    int configuredDelta = mappingp(configuredOutcomes) &&
        stringp(outcome) ? configuredOutcomes[outcome] : 0;
    int eventDelta = mappingp(eventOutcomes) &&
        stringp(outcome) ? eventOutcomes[outcome] : 0;

    if (outcome == "escape" && mappingp(eventOutcomes) &&
        !member(eventOutcomes, outcome))
    {
        eventDelta = eventOutcomes["retreat"];
    }

    if (mappingp(eventData) &&
        eventData["provider"] == "faction patrol" &&
        stringp(eventData["faction path"]) &&
        sizeof(eventData["faction path"]) &&
        stringp(outcome) && intp(configuredDelta) &&
        intp(eventDelta) && configuredDelta == eventDelta)
    {
        ret = configuredDelta;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping updatedTravelEncounterCooldowns(mapping cooldowns,
    mapping eventData, int worldMinute)
{
    mapping ret = mappingp(cooldowns) ? cooldowns + ([]) : ([]);

    foreach (string key in m_indices(ret))
    {
        if (!intp(ret[key]) || ret[key] <= worldMinute)
        {
            m_delete(ret, key);
        }
    }
    if (mappingp(eventData) &&
        stringp(eventData["cooldown key"]) &&
        sizeof(eventData["cooldown key"]) > 0 &&
        intp(eventData["cooldown minutes"]) &&
        eventData["cooldown minutes"] > 0)
    {
        ret[eventData["cooldown key"]] =
            worldMinute + eventData["cooldown minutes"];
    }
    return ret;
}
