//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
protected nomask int validTroopDefinition(string troopType)
{
    int ret = 0;

    if (stringp(troopType) && member(TroopBlueprints, troopType) &&
        mappingp(TroopBlueprints[troopType]))
    {
        mapping blueprint = TroopBlueprints[troopType];

        ret = stringp(blueprint["name"]) &&
            sizeof(blueprint["name"]) &&
            member(({ "ground", "air" }), blueprint["unit type"]) > -1 &&
            intp(blueprint["ground attack"]) &&
            intp(blueprint["air attack"]) &&
            intp(blueprint["defense"]) &&
            intp(blueprint["move"]) &&
            intp(blueprint["unit morale"]) &&
            intp(blueprint["range"]) &&
            intp(blueprint["maximum strength"]) &&
            (blueprint["maximum strength"] > 0);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTroopBlueprint(string troopType)
{
    mapping ret = 0;

    if (validTroopDefinition(troopType))
    {
        ret = TroopBlueprints[troopType] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *getDomainTroopTypes()
{
    return m_indices(TroopBlueprints);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int validFixedEmplacementDefinition(mapping blueprint)
{
    return mappingp(blueprint) &&
        blueprint["emplacement type"] == "fixed" &&
        member(({ "ballista platform", "catapult platform",
            "trebuchet platform" }), blueprint["class"]) >= 0 &&
        intp(blueprint["ground attack"]) &&
        intp(blueprint["air attack"]) &&
        intp(blueprint["defend ground attack"]) &&
        intp(blueprint["defend air attack"]) &&
        intp(blueprint["structure"]) &&
        mappingp(blueprint["henchmen"]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int validSectionReference(mapping section)
{
    return mappingp(section) &&
        section["type"] == "domain section" &&
        stringp(section["holding"]) &&
        member(Locations, section["holding"]) &&
        stringp(section["section"]) &&
        sizeof(section["section"]) &&
        stringp(section["blueprint"]) &&
        member(BuildingComponents, section["blueprint"]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isCommittedDomainUnitProvider(mapping holdings,
    string location, mapping provider)
{
    int ret = mappingp(holdings) && member(holdings, location) &&
        mappingp(provider) &&
        provider["type"] == "domain section" &&
        provider["holding"] == location &&
        stringp(provider["section"]) &&
        stringp(provider["blueprint"]) &&
        mappingp(holdings[location]["upgrades"]) &&
        member(holdings[location]["upgrades"], provider["section"]) &&
        mappingp(holdings[location]["upgrades"][provider["section"]]);

    if (ret)
    {
        mapping project =
            holdings[location]["upgrades"][provider["section"]];
        mapping selections = project["selected sections"];
        ret = 0;

        if (mappingp(selections))
        {
            foreach (string section, mapping selection in selections)
            {
                if (mappingp(selection) &&
                    selection["selection"] == provider["blueprint"])
                {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isCompletedDomainUnitProvider(mapping holdings,
    string location, mapping provider)
{
    int ret = isCommittedDomainUnitProvider(holdings, location, provider);

    if (ret)
    {
        mapping project =
            holdings[location]["upgrades"][provider["section"]];
        ret = intp(project["construction completion"]) &&
            project["construction completion"] <= time() &&
            (!member(project, "condition") ||
                (intp(project["condition"]) &&
                    project["condition"] > 0 &&
                    project["condition"] <= 100));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validDomainCampaignUnit(mapping holdings, string location,
    mapping unit, string requiredStatus)
{
    mapping station = mappingp(unit) &&
        requiredStatus == "mustered" ?
        unit["return station"] :
        (mappingp(unit) ? unit["station"] : 0);
    int ret = mappingp(unit) && unit["status"] == requiredStatus &&
        intp(unit["strength"]) && unit["strength"] > 0 &&
        (!member(unit, "provider active") || unit["provider active"]) &&
        mappingp(unit["home provider"]) && mappingp(station) &&
        unit["home provider"]["holding"] == location &&
        station["holding"] == location &&
        isCommittedDomainUnitProvider(holdings, location,
            unit["home provider"]) &&
        isCommittedDomainUnitProvider(holdings, location, station) &&
        mappingp(getTroopBlueprint(unit["troop type"]));

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int sameSectionReference(mapping left, mapping right)
{
    return validSectionReference(left) && validSectionReference(right) &&
        left["holding"] == right["holding"] &&
        left["section"] == right["section"] &&
        left["blueprint"] == right["blueprint"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask int stationedStrengthAt(mapping roster, mapping station,
    string troopType, string excludedUnitId)
{
    int ret = 0;

    if (mappingp(roster) && mappingp(roster["units"]) &&
        mappingp(station))
    {
        foreach(string unitId, mapping unit in roster["units"])
        {
            if (mappingp(unit) && unitId != excludedUnitId &&
                unit["status"] == "stationed" &&
                unit["troop type"] == troopType &&
                mappingp(unit["station"]) &&
                sameSectionReference(unit["station"], station) &&
                intp(unit["strength"]) && unit["strength"] > 0)
            {
                ret += unit["strength"];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainUnitStationCapacity(mapping station,
    string troopType)
{
    int ret = 0;

    if (validSectionReference(station) &&
        stringp(troopType) &&
        mappingp(BuildingComponents[station["blueprint"]]
            ["default units"]) &&
        intp(BuildingComponents[station["blueprint"]]
            ["default units"][troopType]))
    {
        ret = BuildingComponents[station["blueprint"]]
            ["default units"][troopType];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canStationDomainUnit(mapping roster, string unitId,
    mapping station)
{
    int ret = 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        stringp(unitId) && member(roster["units"], unitId) ?
        roster["units"][unitId] : 0;

    if (mappingp(unit) && unit["status"] == "stationed" &&
        (!member(unit, "provider active") || unit["provider active"]) &&
        mappingp(unit["home provider"]) &&
        validSectionReference(unit["home provider"]) &&
        validSectionReference(station) &&
        station["holding"] == unit["home provider"]["holding"] &&
        intp(unit["strength"]) && unit["strength"] > 0)
    {
        int capacity = domainUnitStationCapacity(station,
            unit["troop type"]);
        int occupied = stationedStrengthAt(roster, station,
            unit["troop type"], unitId);
        ret = capacity > 0 && occupied + unit["strength"] <= capacity;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping *getAvailableDomainUnitStations(mapping holdings,
    mapping roster, string location, string unitId)
{
    mapping *ret = ({});
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        stringp(unitId) && member(roster["units"], unitId) ?
        roster["units"][unitId] : 0;

    if (mappingp(holdings) && member(holdings, location) &&
        mappingp(holdings[location]["upgrades"]) &&
        mappingp(unit) && mappingp(unit["home provider"]) &&
        unit["home provider"]["holding"] == location &&
        unit["status"] == "stationed" &&
        (!member(unit, "provider active") || unit["provider active"]))
    {
        string *sections = sort_array(
            m_indices(holdings[location]["upgrades"]), (: $1 < $2 :));
        foreach (string section in sections)
        {
            mapping project = holdings[location]["upgrades"][section];
            mapping selections = mappingp(project) &&
                mappingp(project["selected sections"]) ?
                project["selected sections"] : ([]);

            foreach (string key, mapping selection in selections)
            {
                string blueprint = mappingp(selection) ?
                    selection["selection"] : 0;
                mapping station = ([
                    "type": "domain section",
                    "holding": location,
                    "section": section,
                    "blueprint": blueprint
                ]);
                int occupied = stationedStrengthAt(roster, station,
                    unit["troop type"], unitId);
                int capacity = domainUnitStationCapacity(station,
                    unit["troop type"]);

                if (isCompletedDomainUnitProvider(holdings, location,
                    station) && !sameSectionReference(unit["station"],
                        station) &&
                    canStationDomainUnit(roster, unitId, station))
                {
                    ret += ({ ([
                        "station": station + ([]),
                        "capacity": capacity,
                        "occupied": occupied,
                        "remaining capacity": capacity - occupied
                    ]) });
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validHomeProvider(mapping provider, string troopType)
{
    int ret = validSectionReference(provider);

    if (ret)
    {
        mapping defaultUnits = BuildingComponents[provider["blueprint"]]
            ["default units"];
        ret = mappingp(defaultUnits) &&
            intp(defaultUnits[troopType]) &&
            (defaultUnits[troopType] > 0);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string providerKey(mapping provider, string troopType)
{
    return sprintf("%s:%s:%s:%s", provider["holding"],
        provider["section"], provider["blueprint"], troopType);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int providerStrength(mapping roster, string key)
{
    int ret = 0;

    foreach(string unitId, mapping unit in roster["units"])
    {
        if (mappingp(unit) && mappingp(unit["home provider"]) &&
            validSectionReference(unit["home provider"]) &&
            stringp(unit["troop type"]) &&
            providerKey(unit["home provider"], unit["troop type"]) == key &&
            intp(unit["strength"]))
        {
            ret += unit["strength"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping copySectionReference(mapping section)
{
    return ([
        "type": section["type"],
        "holding": section["holding"],
        "section": section["section"],
        "blueprint": section["blueprint"]
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping copyUnitRecord(mapping unit)
{
    mapping ret = unit + ([]);

    ret["commander id"] = stringp(unit["commander id"]) ?
        unit["commander id"] : 0;
    m_delete(ret, "unit commander");
    ret["home provider"] = mappingp(unit["home provider"]) ?
        copySectionReference(unit["home provider"]) : 0;
    ret["station"] = mappingp(unit["station"]) ?
        copySectionReference(unit["station"]) : 0;
    ret["return station"] = mappingp(unit["return station"]) ?
        copySectionReference(unit["return station"]) : 0;
    ret["equipment"] = mappingp(unit["equipment"]) ?
        unit["equipment"] + ([]) : 0;
    ret["equipment modifiers"] =
        mappingp(unit["equipment modifiers"]) ?
        unit["equipment modifiers"] + ([]) : 0;

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping createDomainUnitRoster()
{
    // Keep roster state serializable; persistence belongs to its owner.
    return ([
        "units": ([]),
        "provider grants": ([]),
        "provider grant issues": ([]),
        "campaigns": ([]),
        "active campaign": 0,
        "revision": 0
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping copyCampaignResult(mapping result)
{
    mapping ret = mappingp(result) ? result + ([]) : 0;

    if (mappingp(ret) && mappingp(ret["casualties"]))
    {
        ret["casualties"] = ret["casualties"] + ([]);
    }
    if (mappingp(ret) && mappingp(ret["round casualties"]))
    {
        ret["round casualties"] = ret["round casualties"] + ([]);
    }
    if (mappingp(ret) && pointerp(ret["retreated units"]))
    {
        ret["retreated units"] = ret["retreated units"] + ({});
    }
    if (mappingp(ret) && pointerp(ret["round retreated units"]))
    {
        ret["round retreated units"] =
            ret["round retreated units"] + ({});
    }
    if (mappingp(ret) && mappingp(ret["attacker unit"]))
    {
        ret["attacker unit"] = copyUnitRecord(ret["attacker unit"]);
    }
    if (mappingp(ret) && mappingp(ret["defender unit"]))
    {
        ret["defender unit"] = copyUnitRecord(ret["defender unit"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping copyCampaign(mapping campaign)
{
    mapping ret = campaign + ([]);

    ret["participating units"] =
        pointerp(campaign["participating units"]) ?
        campaign["participating units"] + ({}) : ({});
    ret["orders"] = mappingp(campaign["orders"]) ?
        campaign["orders"] + ([]) : ([]);
    ret["result"] = copyCampaignResult(campaign["result"]);
    ret["last round result"] =
        copyCampaignResult(campaign["last round result"]);
    if (mappingp(campaign["attacker unit"]))
    {
        ret["attacker unit"] = copyUnitRecord(campaign["attacker unit"]);
    }
    if (mappingp(campaign["defender unit"]))
    {
        ret["defender unit"] = copyUnitRecord(campaign["defender unit"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getActiveDomainCampaign(mapping roster)
{
    mapping ret = 0;

    if (mappingp(roster) && mappingp(roster["campaigns"]) &&
        stringp(roster["active campaign"]) &&
        member(roster["campaigns"], roster["active campaign"]) &&
        mappingp(roster["campaigns"][roster["active campaign"]]))
    {
        ret = copyCampaign(
            roster["campaigns"][roster["active campaign"]]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUnit(mapping roster, string unitId)
{
    mapping ret = 0;

    if (mappingp(roster) && mappingp(roster["units"]) &&
        stringp(unitId) && member(roster["units"], unitId) &&
        mappingp(roster["units"][unitId]))
    {
        ret = copyUnitRecord(roster["units"][unitId]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUnitRoster(mapping roster)
{
    mapping ret = ([]);

    if (mappingp(roster) && mappingp(roster["units"]))
    {
        foreach(string unitId, mapping unit in roster["units"])
        {
            if (mappingp(unit))
            {
                ret[unitId] = copyUnitRecord(unit);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int addDomainUnit(mapping roster, string unitId,
    string troopType, mapping provider, int strength)
{
    int ret = 0;

    if (mappingp(roster) && mappingp(roster["units"]) &&
        stringp(unitId) && sizeof(unitId) &&
        !member(roster["units"], unitId) &&
        validTroopDefinition(troopType) &&
        validHomeProvider(provider, troopType) &&
        intp(strength) && (strength > 0))
    {
        mapping blueprint = TroopBlueprints[troopType];
        int grantedStrength =
            BuildingComponents[provider["blueprint"]]["default units"]
                [troopType];
        string key = providerKey(provider, troopType);
        int stationedStrength = stationedStrengthAt(roster, provider,
            troopType, 0);
        int stationCapacity = domainUnitStationCapacity(provider,
            troopType);

        if (strength <= blueprint["maximum strength"] &&
            providerStrength(roster, key) + strength <= grantedStrength &&
            stationCapacity > 0 &&
            stationedStrength + strength <= stationCapacity)
        {
            roster["units"][unitId] = ([
                "unit id": unitId,
                "troop type": troopType,
                "strength": strength,
                "home provider": copySectionReference(provider),
                "station": copySectionReference(provider),
                "provider active": 1,
                "status": "stationed",
                "deployment": 0,
                "return station": 0
            ]);
            roster["revision"]++;
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int stationDomainUnit(mapping roster, string unitId,
    mapping station)
{
    int ret = 0;

    if (canStationDomainUnit(roster, unitId, station) &&
        !sameSectionReference(roster["units"][unitId]["station"], station))
    {
        roster["units"][unitId]["station"] =
            copySectionReference(station);
        roster["revision"]++;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int updateDomainUnitProvider(mapping roster, string holding,
    string section, string *activeBlueprints)
{
    int ret = 0;

    if (mappingp(roster) && mappingp(roster["units"]) &&
        stringp(holding) && stringp(section) && pointerp(activeBlueprints))
    {
        foreach (string unitId, mapping unit in roster["units"])
        {
            if (mappingp(unit) && mappingp(unit["home provider"]) &&
                unit["home provider"]["holding"] == holding &&
                unit["home provider"]["section"] == section &&
                (!member(unit, "provider active") ||
                    unit["provider active"]) &&
                member(activeBlueprints,
                    unit["home provider"]["blueprint"]) < 0)
            {
                unit["provider active"] = 0;
                if (unit["status"] == "stationed")
                {
                    unit["status"] = "unavailable";
                    unit["station"] = 0;
                }
                roster["revision"]++;
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int musterDomainUnit(mapping roster, string unitId,
    string deploymentId)
{
    int ret = 0;
    mapping campaign = getActiveDomainCampaign(roster);
    int campaignAllowsMuster = !mappingp(campaign) ||
        campaign["status"] != "orders" ||
        campaign["id"] == deploymentId;

    if (campaignAllowsMuster && mappingp(roster) &&
        mappingp(roster["units"]) &&
        stringp(unitId) && member(roster["units"], unitId) &&
        mappingp(roster["units"][unitId]) &&
        roster["units"][unitId]["status"] == "stationed" &&
        (!member(roster["units"][unitId], "provider active") ||
            roster["units"][unitId]["provider active"]) &&
        validSectionReference(roster["units"][unitId]["station"]) &&
        stringp(deploymentId) && sizeof(deploymentId))
    {
        roster["units"][unitId]["return station"] =
            copySectionReference(roster["units"][unitId]["station"]);
        roster["units"][unitId]["station"] = 0;
        roster["units"][unitId]["deployment"] = deploymentId;
        roster["units"][unitId]["status"] = "mustered";
        roster["revision"]++;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int recallDomainUnit(mapping roster, string unitId,
    string deploymentId)
{
    int ret = 0;
    mapping campaign;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        stringp(unitId) && member(roster["units"], unitId) ?
        roster["units"][unitId] : 0;
    mapping returnStation = mappingp(unit) ? unit["return station"] : 0;
    string troopType = mappingp(unit) ? unit["troop type"] : 0;
    int strength = mappingp(unit) && intp(unit["strength"]) ?
        unit["strength"] : 0;
    int providerActive = mappingp(unit) &&
        (!member(unit, "provider active") || unit["provider active"]);
    int stationCapacity = domainUnitStationCapacity(returnStation,
        troopType);
    int occupied = stationedStrengthAt(roster, returnStation, troopType,
        unitId);
    int stationAvailable = !providerActive ||
        (strength > 0 && stationCapacity > 0 &&
            occupied + strength <= stationCapacity);
    int campaignCanRecall = 1;

    if (mappingp(roster) && mappingp(roster["campaigns"]) &&
        stringp(deploymentId) && member(roster["campaigns"], deploymentId))
    {
        campaign = roster["campaigns"][deploymentId];
        campaignCanRecall = !mappingp(campaign) ||
            campaign["status"] != "orders";
    }

    if (campaignCanRecall && mappingp(roster) &&
        mappingp(roster["units"]) &&
        mappingp(unit) && unit["status"] == "mustered" &&
        stringp(deploymentId) &&
        unit["deployment"] == deploymentId &&
        validSectionReference(returnStation) && stationAvailable)
    {
        unit["station"] = providerActive ?
            copySectionReference(returnStation) : 0;
        unit["return station"] = 0;
        unit["deployment"] = 0;
        unit["status"] = providerActive ?
            "stationed" : "unavailable";
        roster["revision"]++;
        ret = 1;
    }
    return ret;
}
