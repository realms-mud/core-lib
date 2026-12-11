//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/units.c";

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getFixedEmplacementBlueprint(string blueprint)
{
    mapping ret = 0;

    if (stringp(blueprint) && member(BuildingComponents, blueprint) &&
        validFixedEmplacementDefinition(BuildingComponents[blueprint]))
    {
        mapping definition = BuildingComponents[blueprint];
        ret = ([
            "name": blueprint,
            "type": "fixed",
            "class": definition["class"],
            "ground attack": definition["ground attack"],
            "air attack": definition["air attack"],
            "defend ground attack":
                definition["defend ground attack"],
            "defend air attack": definition["defend air attack"],
            "structure": definition["structure"],
            "crew": definition["henchmen"] + ([])
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping troopProviderGrantReport(string blueprint)
{
    mapping ret = 0;

    if (stringp(blueprint) && member(BuildingComponents, blueprint))
    {
        mapping definition = BuildingComponents[blueprint];
        ret = ([
            "grants": ([]),
            "unresolved types": ({}),
            "complete": 1
        ]);

        if (!validFixedEmplacementDefinition(definition) &&
            mappingp(definition["default units"]))
        {
            foreach (string troopType, mixed strength
                in definition["default units"])
            {
                if (validTroopDefinition(troopType) && intp(strength) &&
                    strength > 0)
                {
                    ret["grants"][troopType] = strength;
                }
                else
                {
                    ret["unresolved types"] += ({ troopType });
                }
            }
        }
        ret["unresolved types"] =
            sort_array(ret["unresolved types"], (: $1 < $2 :));
        ret["complete"] = !sizeof(ret["unresolved types"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTroopProviderGrantReport(string blueprint)
{
    return troopProviderGrantReport(blueprint);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTroopProviderGrants(string blueprint)
{
    mapping ret = 0;
    mapping report = troopProviderGrantReport(blueprint);
    if (mappingp(report) && report["complete"])
    {
        ret = report["grants"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int sameProviderReference(mapping first, mapping second)
{
    return mappingp(first) && mappingp(second) &&
        first["holding"] == second["holding"] &&
        first["section"] == second["section"] &&
        first["blueprint"] == second["blueprint"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask int providerGrantIssueIsCurrent(mapping roster,
    string constructionId, mapping provider)
{
    mapping issue = roster["provider grant issues"][constructionId];
    return mappingp(issue) &&
        sameProviderReference(issue["provider"], provider);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int refreshProviderGrantIssue(mapping roster,
    string constructionId, mapping provider, mapping report)
{
    int ret = 0;
    if (providerGrantIssueIsCurrent(roster, constructionId, provider))
    {
        if (report["complete"])
        {
            m_delete(roster["provider grant issues"], constructionId);
        }
        else
        {
            roster["provider grant issues"][constructionId]
                ["unresolved types"] = report["unresolved types"] + ({});
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int existingProviderGrantMatches(mapping roster,
    string constructionId, mapping provider)
{
    return mappingp(roster["provider grants"][constructionId]) &&
        sameProviderReference(roster["provider grants"][constructionId],
            provider);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int grantProviderTroopUnits(mapping roster,
    string constructionId, mapping provider, mapping grants)
{
    int ret = 1;

    foreach (string troopType, int strength in grants)
    {
        mapping troop = getTroopBlueprint(troopType);
        int remaining = strength;
        int unitNumber = 1;

        while (remaining > 0 && ret)
        {
            int unitStrength = min(({ remaining,
                troop["maximum strength"] }));
            string unitId = sprintf("%s:%s:%d", constructionId,
                troopType, unitNumber++);
            if (member(roster["units"], unitId))
            {
                mapping existing = roster["units"][unitId];
                ret = mappingp(existing) &&
                    existing["troop type"] == troopType &&
                    existing["strength"] == unitStrength &&
                    sameProviderReference(existing["home provider"],
                        provider);
            }
            else
            {
                ret = addDomainUnit(roster, unitId, troopType, provider,
                    unitStrength);
            }
            remaining -= unitStrength;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int grantDomainUnitProvider(mapping roster,
    string constructionId, mapping provider)
{
    int ret = 0;
    mapping report = mappingp(provider) ?
        troopProviderGrantReport(provider["blueprint"]) : 0;

    if (mappingp(roster) && mappingp(roster["units"]) &&
        stringp(constructionId) && sizeof(constructionId) &&
        validSectionReference(provider) && mappingp(report))
    {
        if (!mappingp(roster["provider grants"]))
        {
            roster["provider grants"] = ([]);
        }
        if (!mappingp(roster["provider grant issues"]))
        {
            roster["provider grant issues"] = ([]);
        }

        ret = refreshProviderGrantIssue(roster, constructionId, provider,
            report);
        if (!ret && report["complete"])
        {
            ret = member(roster["provider grants"], constructionId) ?
                existingProviderGrantMatches(roster, constructionId,
                    provider) :
                grantProviderTroopUnits(roster, constructionId, provider,
                    report["grants"]);
            if (ret && !member(roster["provider grants"], constructionId))
            {
                roster["provider grants"][constructionId] =
                    copySectionReference(provider);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recordProviderGrantIssue(mapping roster,
    string constructionId, mapping provider, mapping report)
{
    int ret = 0;
    if (member(roster["provider grant issues"], constructionId))
    {
        ret = providerGrantIssueIsCurrent(roster, constructionId, provider);
        if (ret)
        {
            roster["provider grant issues"][constructionId]
                ["unresolved types"] = report["unresolved types"] + ({});
        }
    }
    else
    {
        roster["provider grant issues"][constructionId] = ([
            "provider": copySectionReference(provider),
            "unresolved types": report["unresolved types"] + ({})
        ]);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int recordUnresolvedDomainUnitProvider(mapping roster,
    string constructionId, mapping provider)
{
    int ret = 0;
    mapping report = mappingp(provider) ?
        troopProviderGrantReport(provider["blueprint"]) : 0;

    if (mappingp(roster) && mappingp(roster["units"]) &&
        stringp(constructionId) && sizeof(constructionId) &&
        validSectionReference(provider) && mappingp(report) &&
        !report["complete"] &&
        (!mappingp(roster["provider grants"]) ||
            !member(roster["provider grants"], constructionId)))
    {
        if (!mappingp(roster["provider grants"]))
        {
            roster["provider grants"] = ([]);
        }
        if (!mappingp(roster["provider grant issues"]))
        {
            roster["provider grant issues"] = ([]);
        }
        ret = recordProviderGrantIssue(roster, constructionId, provider,
            report);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUnitProviderGrantIssues(mapping roster)
{
    mapping ret = ([]);

    if (mappingp(roster) && mappingp(roster["provider grant issues"]))
    {
        foreach (string constructionId, mapping issue
            in roster["provider grant issues"])
        {
            if (mappingp(issue) && mappingp(issue["provider"]) &&
                pointerp(issue["unresolved types"]))
            {
                ret[constructionId] = ([
                    "provider": copySectionReference(issue["provider"]),
                    "unresolved types": issue["unresolved types"] + ({})
                ]);
            }
        }
    }
    return ret;
}
