//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string *structuralSegments(string location, string section)
{
    string *ret = ({});
    mapping locationData = member(Locations, location) ?
        Locations[location] : 0;
    mapping anchors = mappingp(locationData) &&
        mappingp(locationData["structural component segment anchors"]) ?
        locationData["structural component segment anchors"] : 0;

    if (mappingp(locationData) && mappingp(anchors) &&
        member(anchors, section) &&
        pointerp(anchors[section]) && sizeof(anchors[section]) &&
        stringp(locationData["authored region"]))
    {
        object authoredRegion =
            load_object(locationData["authored region"]);
        foreach (mixed segment in anchors[section])
        {
            if (stringp(segment) &&
                regexp(({ segment }), "^[0-9]+x[0-9]+$"))
            {
                int x = to_int(regreplace(segment, "x[0-9]+$", "", 1));
                int y = to_int(regreplace(segment, "^[0-9]+x", "", 1));
                mapping cell = objectp(authoredRegion) ?
                    authoredRegion->coordinateToMapping(x, y) : 0;

                if (mappingp(cell) && cell["is placed"] &&
                    objectp(cell["environment"]))
                {
                    ret += ({ segment });
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int projectIsRepairableStructure(mapping project)
{
    int ret = mappingp(project) &&
        stringp(project["name"]) &&
        member(CastleComponents, project["name"]) &&
        mappingp(project["selected sections"]) &&
        intp(project["construction completion"]) &&
        project["construction completion"] <= time() &&
        (!member(project, "active") || project["active"]) &&
        (!member(project, "disabled") || !project["disabled"]);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int structureCondition(mapping project)
{
    int ret = mappingp(project) && member(project, "condition") &&
        intp(project["condition"]) ? project["condition"] : 100;

    if (ret < 0 || ret > 100)
    {
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int structuralRepairIsOpen(mapping holding)
{
    return mappingp(holding) &&
        !stringp(holding["active domain campaign"]) &&
        !stringp(holding["defending domain campaign"]) &&
        !stringp(holding["active npc enclave campaign"]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getCommittedDomainStructuresForPlayer(object player,
    string location)
{
    mapping ret = ([]);
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;

    if (objectp(player) && mappingp(holdings) &&
        member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        mappingp(holdings[location]["upgrades"]))
    {
        foreach (string section, mapping project
            in holdings[location]["upgrades"])
        {
            string *segments = structuralSegments(location, section);
            if (sizeof(segments) && projectIsRepairableStructure(project))
            {
                ret[section] = ([
                    "section": section,
                    "name": project["name"],
                    "segments": segments,
                    "condition": structureCondition(project)
                ]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int damageDomainStructuresAtSegment(object player,
    mapping holdings, string location, string segment, int damage)
{
    int ret = 0;
    mapping structures = getCommittedDomainStructuresForPlayer(player,
        location);

    if (objectp(player) && mappingp(holdings) &&
        member(holdings, location) && stringp(segment) &&
        intp(damage) && damage > 0 &&
        member(player->getPlayerHoldingLocations(), location) > -1)
    {
        foreach (string section, mapping structure in structures)
        {
            if (member(structure["segments"], segment) >= 0 &&
                structure["condition"] > 0)
            {
                mapping project = holdings[location]["upgrades"][section];
                project["condition"] =
                    max(({ 0, structure["condition"] - damage }));
                ret++;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainStructureRepairMaterialsForPlayer(
    object player, string location, string section)
{
    mapping ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping structures = getCommittedDomainStructuresForPlayer(player,
        location);

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        mappingp(structures) && member(structures, section) &&
        structures[section]["condition"] < 100 &&
        structuralRepairIsOpen(holdings[location]))
    {
        mapping project = holdings[location]["upgrades"][section];
        mapping selectedSections = project["selected sections"];
        mapping required = ([]);
        object service = getService("domain");

        if (objectp(service))
        {
            foreach (string selectedSection, mapping selection
                in selectedSections)
            {
                mapping sectionMaterials =
                    service->getSectionRepairMaterialRequirements(player,
                        project["name"], selectedSection, selection, 100);
                if (mappingp(sectionMaterials))
                {
                    foreach (string material, int amount in sectionMaterials)
                    {
                        required[material] += amount;
                    }
                }
            }
        }

        if (sizeof(required))
        {
            ret = ([]);
            int missing = 100 - structures[section]["condition"];
            foreach (string material, int amount in required)
            {
                ret[material] = (amount * missing + 99) / 100;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int repairDomainStructureForPlayer(object player,
    string location, string section)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping structures = getCommittedDomainStructuresForPlayer(player,
        location);
    object service = getService("domain");

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        objectp(service) && mappingp(structures) &&
        member(structures, section) &&
        structuralRepairIsOpen(holdings[location]))
    {
        mapping structure = structures[section];
        mapping requiredMaterials =
            getDomainStructureRepairMaterialsForPlayer(player, location,
                section);

        if (structure["condition"] < 100 &&
            mappingp(requiredMaterials) && sizeof(requiredMaterials))
        {
            mapping consumption = service->consumeConstructionMaterials(
                player, location, requiredMaterials);

            if (mappingp(consumption))
            {
                mapping project = holdings[location]["upgrades"][section];
                int hadCondition = member(project, "condition");
                int oldCondition = structure["condition"];
                project["condition"] = 100;

                mixed saveFailure = catch(ret = player->persistPlayerState(
                    consumption["removed items"]); nolog);
                if (ret)
                {
                    service->destroyConsumedConstructionMaterials(
                        consumption);
                }
                else
                {
                    if (hadCondition)
                    {
                        project["condition"] = oldCondition;
                    }
                    else
                    {
                        m_delete(project, "condition");
                    }

                    if (!service->restoreConstructionMaterials(player,
                        consumption))
                    {
                        raise_error("Could not restore materials after a "
                            "failed structural repair.\n");
                    }

                    int uncertainSave =
                        function_exists("domainProjectStartNeedsReconnect",
                            player) &&
                        player->domainProjectStartNeedsReconnect();
                    if (saveFailure && !uncertainSave)
                    {
                        raise_error(sprintf("Could not persist structural "
                            "repair: %O\n", saveFailure));
                    }
                    if (uncertainSave)
                    {
                        ret = 2;
                    }
                }
            }
        }
    }
    return ret;
}
