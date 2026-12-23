//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

private mapping fixedMaterials = ([
    "metal": "iron",
    "wood": "pine",
    "leather": "leather",
    "textile": "linen"
]);

private mapping troopEquipmentProfiles = ([
    "knight": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/long-sword.c",
        "weapon recipe": "long sword",
        "armor blueprint": "/lib/instances/items/armor/heavy-armor/plate-armor.c",
        "armor recipe": "plate armor",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "man-at-arms": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/broad-sword.c",
        "weapon recipe": "broad sword",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/chainmail.c",
        "armor recipe": "chainmail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "men-at-arms": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/broad-sword.c",
        "weapon recipe": "broad sword",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/chainmail.c",
        "armor recipe": "chainmail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "spearman": ([
        "weapon blueprint": "/lib/instances/items/weapons/pole-arms/spear.c",
        "weapon recipe": "spear",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/chainmail.c",
        "armor recipe": "chainmail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "swordsman": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/long-sword.c",
        "weapon recipe": "long sword",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/chainmail.c",
        "armor recipe": "chainmail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "light infantry": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/short-sword.c",
        "weapon recipe": "short sword",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "linen" ])
        ])
    ]),
    "archer": ([
        "weapon blueprint": "/lib/instances/items/weapons/bows/short-bow.c",
        "weapon recipe": "short bow",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "linen" ]),
            "pine": ([ "weapon": "pine", "armor": "linen" ])
        ])
    ]),
    "axeman": ([
        "weapon blueprint": "/lib/instances/items/weapons/axes/battle-axe.c",
        "weapon recipe": "battle axe",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/ring-mail.c",
        "armor recipe": "ring mail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "crossbowman": ([
        "weapon blueprint": "/lib/instances/items/weapons/crossbows/crossbow.c",
        "weapon recipe": "crossbow",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/chainmail.c",
        "armor recipe": "chainmail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "cavalry": ([
        "weapon blueprint": "/lib/instances/items/weapons/pole-arms/lance.c",
        "weapon recipe": "lance",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/hauberk.c",
        "armor recipe": "hauberk",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "light cavalry": ([
        "weapon blueprint": "/lib/instances/items/weapons/pole-arms/spear.c",
        "weapon recipe": "spear",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/ring-mail.c",
        "armor recipe": "ring mail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "heavy cavalry": ([
        "weapon blueprint": "/lib/instances/items/weapons/pole-arms/lance.c",
        "weapon recipe": "lance",
        "armor blueprint": "/lib/instances/items/armor/heavy-armor/plate-mail.c",
        "armor recipe": "plate mail",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "aegis guard": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/broad-sword.c",
        "weapon recipe": "broad sword",
        "armor blueprint": "/lib/instances/items/armor/heavy-armor/plate-armor.c",
        "armor recipe": "plate armor",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "auxiliary": ([
        "weapon blueprint": "/lib/instances/items/weapons/pole-arms/spear.c",
        "weapon recipe": "spear",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "linen" ])
        ])
    ]),
    "henchman": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/short-sword.c",
        "weapon recipe": "short sword",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/hard-leather.c",
        "armor recipe": "hard leather",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "linen" ])
        ])
    ]),
    "bombadier": ([
        "weapon blueprint": "/lib/instances/items/weapons/crossbows/crossbow.c",
        "weapon recipe": "crossbow",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "linen" ])
        ])
    ]),
    "mage": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/quarterstaff.c",
        "weapon recipe": "quarterstaff",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "linen" ]),
            "pine": ([ "weapon": "pine", "armor": "linen" ])
        ])
    ]),
    "aeromancer": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/staff.c",
        "weapon recipe": "staff",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "linen" ]),
            "pine": ([ "weapon": "pine", "armor": "linen" ])
        ])
    ]),
    "aquamancer": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/staff.c",
        "weapon recipe": "staff",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "linen" ]),
            "pine": ([ "weapon": "pine", "armor": "linen" ])
        ])
    ]),
    "cryomancer": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/quarterstaff.c",
        "weapon recipe": "quarterstaff",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "linen" ]),
            "pine": ([ "weapon": "pine", "armor": "linen" ])
        ])
    ]),
    "geomancer": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/quarterstaff.c",
        "weapon recipe": "quarterstaff",
        "armor blueprint": "/lib/instances/items/armor/medium-armor/ring-mail.c",
        "armor recipe": "ring mail",
        "material choices": ([
            "iron": ([ "weapon": "pine", "armor": "iron" ])
        ])
    ]),
    "necromancer": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/staff.c",
        "weapon recipe": "staff",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "linen" ]),
            "pine": ([ "weapon": "pine", "armor": "linen" ])
        ])
    ]),
    "oneiromancer": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/wand.c",
        "weapon recipe": "wand",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "linen" ]),
            "pine": ([ "weapon": "pine", "armor": "linen" ])
        ])
    ]),
    "pyromancer": ([
        "weapon blueprint": "/lib/instances/items/weapons/staffs/staff.c",
        "weapon recipe": "staff",
        "armor blueprint": "/lib/instances/items/armor/light-armor/padded-armor.c",
        "armor recipe": "padded armor",
        "material choices": ([
            "cedar": ([ "weapon": "cedar", "armor": "leather" ]),
            "pine": ([ "weapon": "pine", "armor": "leather" ])
        ])
    ]),
    "phaedra": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/long-sword.c",
        "weapon recipe": "long sword",
        "armor blueprint": "/lib/instances/items/armor/heavy-armor/plate-armor.c",
        "armor recipe": "plate armor",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ]),
    "scion of dhuras": ([
        "weapon blueprint": "/lib/instances/items/weapons/swords/long-sword.c",
        "weapon recipe": "long sword",
        "armor blueprint": "/lib/instances/items/armor/heavy-armor/plate-armor.c",
        "armor recipe": "plate armor",
        "material choices": ([
            "iron": ([ "weapon": "iron", "armor": "iron" ])
        ])
    ])
]);

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public nomask int isDomainUnitEquipmentSupported(string troopType)
{
    return stringp(troopType) &&
        mappingp(troopEquipmentProfiles[troopType]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isMetalMaterial(object materials, string material)
{
    mapping data = materials->getMaterialData(material);
    return mappingp(data) && data["class"] == "metal";
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping materialChoicesForProfile(mapping profile)
{
    mapping ret = ([]);
    mapping choices = mappingp(profile) ?
        profile["material choices"] : 0;
    mapping metalTemplate = 0;
    object materials = getService("materials");

    if (mappingp(choices))
    {
        foreach (string choice in m_indices(choices))
        {
            mapping selected = choices[choice];
            if (isMetalMaterial(materials, selected["weapon"]) ||
                isMetalMaterial(materials, selected["armor"]))
            {
                if (!mappingp(metalTemplate))
                {
                    metalTemplate = selected + ([]);
                }
            }
            else
            {
                ret[choice] = selected + ([]);
            }
        }
    }
    if (mappingp(metalTemplate))
    {
        foreach (string metal in materials->getMaterialsByClass("metal"))
        {
            mapping selected = metalTemplate + ([]);
            if (isMetalMaterial(materials, selected["weapon"]))
            {
                selected["weapon"] = metal;
            }
            if (isMetalMaterial(materials, selected["armor"]))
            {
                selected["armor"] = metal;
            }
            ret[metal] = selected;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUnitEquipmentProfile(string troopType)
{
    mapping ret = 0;
    mapping profile = troopEquipmentProfiles[troopType];

    if (mappingp(profile))
    {
        ret = profile + ([]);
        ret["material choices"] = materialChoicesForProfile(profile);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasOperationalFacility(object player, string location,
    string blueprint)
{
    int ret = 0;
    mapping holdings = player->getDomainHoldingsForService();
    mapping holding = mappingp(holdings) ? holdings[location] : 0;
    mapping upgrades = mappingp(holding) ? holding["upgrades"] : 0;

    if (mappingp(upgrades))
    {
        foreach (string element, mapping upgrade in upgrades)
        {
            mapping sections = mappingp(upgrade) ?
                upgrade["selected sections"] : 0;
            int completed = mappingp(upgrade) &&
                intp(upgrade["construction completion"]) &&
                upgrade["construction completion"] <= time() &&
                (!member(upgrade, "condition") ||
                    (intp(upgrade["condition"]) &&
                        upgrade["condition"] > 0));

            if (completed && mappingp(sections))
            {
                foreach (string section, mapping selection in sections)
                {
                    if (mappingp(selection) &&
                        selection["selection"] == blueprint)
                    {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string equipmentFacilityReference(string location,
    string element, string section)
{
    return sprintf("troop equipment facility:%s:%s:%s", location, element,
        section);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainTroopEquipmentFacilitiesForPlayer(
    object player, string location)
{
    mapping ret = ([]);
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping holding = mappingp(holdings) ? holdings[location] : 0;
    mapping upgrades = mappingp(holding) ? holding["upgrades"] : 0;

    if (mappingp(upgrades))
    {
        foreach (string element, mapping upgrade in upgrades)
        {
            mapping sections = mappingp(upgrade) ?
                upgrade["selected sections"] : 0;
            int operational = mappingp(upgrade) &&
                intp(upgrade["construction completion"]) &&
                upgrade["construction completion"] <= time() &&
                (!member(upgrade, "condition") ||
                    (intp(upgrade["condition"]) &&
                        upgrade["condition"] > 0));

            if (operational && mappingp(sections))
            {
                foreach (string section, mapping selection in sections)
                {
                    string profession = mappingp(selection) ?
                        selection["selection"] : 0;
                    if (member(({ "weaponsmith", "armorer" }),
                        profession) >= 0)
                    {
                        string reference = equipmentFacilityReference(
                            location, element, section);
                        ret[reference] = ([
                            "reference": reference,
                            "element": element,
                            "section": section,
                            "profession": profession,
                            "skill": profession == "weaponsmith" ?
                                "weapon smithing" : "armorer"
                        ]);
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int anotherWorkerAssignedToEquipmentFacility(
    mapping staff, string reference, string rosterId)
{
    int ret = 0;
    if (mappingp(staff))
    {
        foreach (string workerId, object worker in staff)
        {
            mapping assignment = objectp(worker) ?
                worker->dutyAssignment() : 0;
            if (workerId != rosterId && mappingp(assignment) &&
                assignment["duty"] == "troop equipment facility" &&
                assignment["reference"] == reference)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignDomainTroopEquipmentFacilityWorkerForPlayer(
    object player, string location, string reference, string rosterId)
{
    mapping facilities =
        getDomainTroopEquipmentFacilitiesForPlayer(player, location);
    mapping facility = mappingp(facilities) ? facilities[reference] : 0;
    mapping staff = objectp(player) ?
        player->getHenchmen("all", location) : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    mapping assignment = objectp(worker) ? worker->dutyAssignment() : 0;
    int alreadyAssigned = mappingp(assignment) &&
        assignment["duty"] == "troop equipment facility" &&
        assignment["reference"] == reference;
    int eligible = objectp(worker) && mappingp(staff) &&
        member(staff, rosterId) && staff[rosterId] == worker &&
        mappingp(facility) && worker->type() == facility["profession"] &&
        worker->getSkill(facility["skill"]) >= 10 &&
        !worker->isHirelingExpired();
    int ret = 0;

    if (alreadyAssigned && eligible)
    {
        ret = 1;
    }
    else if (eligible && worker->activity() == "idle" &&
        !mappingp(assignment) &&
        !anotherWorkerAssignedToEquipmentFacility(staff, reference,
            rosterId))
    {
        ret = getService("domain")->assignHenchmanToDutyForPlayer(player,
            rosterId, "troop equipment facility", reference);
        if (ret && !player->persistDomainStockStateForService())
        {
            if (!worker->releaseDuty("troop equipment facility", reference))
            {
                raise_error("Could not roll back troop equipment staff "
                    "assignment.\n");
            }
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseDomainTroopEquipmentFacilityWorkerForPlayer(
    object player, string location, string reference, string rosterId)
{
    mapping staff = objectp(player) ?
        player->getHenchmen("all", location) : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    mapping assignment = objectp(worker) ? worker->dutyAssignment() : 0;
    string prefix = sprintf("troop equipment facility:%s:", location);
    int valid = objectp(worker) && mappingp(staff) &&
        member(staff, rosterId) && staff[rosterId] == worker &&
        stringp(reference) && strstr(reference, prefix) == 0 &&
        mappingp(assignment) &&
        assignment["duty"] == "troop equipment facility" &&
        assignment["reference"] == reference;
    int ret = 0;

    if (valid && worker->releaseDuty("troop equipment facility", reference))
    {
        if (player->persistDomainStockStateForService())
        {
            ret = 1;
        }
        else
        {
            if (!worker->assignDuty("troop equipment facility", reference))
            {
                raise_error("Could not roll back troop equipment staff "
                    "release.\n");
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasQualifiedFacilityStaff(object player,
    string location, string profession, string skill)
{
    int ret = 0;
    mapping staff = player->getHenchmen("all", location);
    mapping facilities =
        getDomainTroopEquipmentFacilitiesForPlayer(player, location);

    if (mappingp(staff))
    {
        foreach (string rosterId, object worker in staff)
        {
            mapping assignment = objectp(worker) ?
                worker->dutyAssignment() : 0;
            mapping facility = mappingp(assignment) &&
                assignment["duty"] == "troop equipment facility" &&
                mappingp(facilities) ?
                facilities[assignment["reference"]] : 0;

            if (objectp(worker) && worker->type() == profession &&
                worker->activity() == "troop equipment facility" &&
                mappingp(facility) &&
                facility["profession"] == profession &&
                facility["skill"] == skill &&
                worker->getSkill(skill) >= 10 &&
                !worker->isHirelingExpired())
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping selectedMaterials(mapping profile, string material)
{
    mapping ret = 0;
    mapping choices = mappingp(profile) ?
        profile["material choices"] : 0;

    if (mappingp(choices) && mappingp(choices[material]))
    {
        ret = choices[material] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping addRecipeMaterials(object materials,
    mapping requirements, mapping recipe, mapping selected, string equipment)
{
    mapping ret = requirements;

    if (mappingp(recipe))
    {
        foreach (string materialClass, int quantity in recipe)
        {
            if (quantity > 0)
            {
                string material = selected[equipment];
                mapping data = materials->getMaterialData(material);

                if (!mappingp(data) || data["class"] != materialClass)
                {
                    material = fixedMaterials[materialClass];
                }
                data = materials->getMaterialData(material);
                if (mappingp(data) && data["class"] == materialClass)
                {
                    string itemPath = sprintf(
                        "/lib/instances/items/materials/%s/%s.c",
                        materialClass, material);
                    ret[itemPath] = intp(ret[itemPath]) ?
                        ret[itemPath] + quantity : quantity;
                }
                else
                {
                    ret = 0;
                }
            }
        }
    }
    else
    {
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping equipmentRequirements(mapping profile,
    mapping selected, int strength)
{
    mapping ret = ([]);
    object materials = getService("materials");
    mapping weapon = materials->getBlueprintCraftingMaterials(
        profile["weapon recipe"]);
    mapping armor = materials->getBlueprintCraftingMaterials(
        profile["armor recipe"]);

    if (strength > 0 && mappingp(weapon) && mappingp(armor))
    {
        ret = addRecipeMaterials(materials, ret, weapon, selected, "weapon");
        if (mappingp(ret))
        {
            ret = addRecipeMaterials(materials, ret, armor, selected, "armor");
        }
        if (mappingp(ret))
        {
            foreach (string item, int quantity in ret)
            {
                ret[item] = quantity * strength;
            }
        }
    }
    else
    {
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping equipmentStatistics(mapping profile,
    mapping selected)
{
    mapping ret = 0;
    object materials = getService("materials");
    object weapon = clone_object(profile["weapon blueprint"]);
    object armor = clone_object(profile["armor blueprint"]);

    if (objectp(weapon) && objectp(armor) &&
        weapon->set("material", selected["weapon"]) &&
        armor->set("material", selected["armor"]))
    {
        mapping weaponStats = materials->getItemSummary(weapon);
        mapping armorStats = materials->getItemSummary(armor);

        if (mappingp(weaponStats) && intp(weaponStats["Damage"]) &&
            mappingp(armorStats) && intp(armorStats["Soak"]))
        {
            ret = ([
                "weapon blueprint": profile["weapon blueprint"],
                "weapon material": selected["weapon"],
                "weapon damage": weaponStats["Damage"],
                "armor blueprint": profile["armor blueprint"],
                "armor material": selected["armor"],
                "armor soak": armorStats["Soak"],
                "attack": to_float(weaponStats["Damage"]) / 100.0,
                "defense": to_float(armorStats["Soak"]) / 100.0
            ]);
        }
    }
    if (objectp(weapon))
    {
        destruct(weapon);
    }
    if (objectp(armor))
    {
        destruct(armor);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping storehouseRecord(mapping storehouse)
{
    mapping ret = mappingp(storehouse) ? storehouse + ([]) : ([]);
    m_delete(ret, "active");
    m_delete(ret, "capacity");
    m_delete(ret, "floorplan");
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validEquipmentRequest(object player, string location,
    mapping unit, mapping profile, mapping selected, mapping requirements)
{
    int ret = objectp(player) &&
        isDomainUnitEquipmentSupported(unit["troop type"]) &&
        unit["status"] == "stationed" && mappingp(selected) &&
        mappingp(requirements) && sizeof(requirements) &&
        hasOperationalFacility(player, location, "weaponsmith") &&
        hasOperationalFacility(player, location, "armorer") &&
        hasQualifiedFacilityStaff(player, location, "weaponsmith",
            "weapon smithing") &&
        hasQualifiedFacilityStaff(player, location, "armorer", "armorer") &&
        !getService("domain")->domainStorehouseTransferNeedsReconnect(player);

    if (ret)
    {
        mapping storehouse =
            getService("domain")->getDomainStorehouse(player, location);
        mapping inventory = mappingp(storehouse["inventory"]) ?
            storehouse["inventory"] : ([]);
        object warehouse = getService("warehouse");

        ret = storehouse["active"];
        foreach (string item, int quantity in requirements)
        {
            ret &&= warehouse->isRegisteredWarehouseCommodity(player, item) &&
                intp(inventory[item]) && inventory[item] >= quantity;
        }
        ret &&= mappingp(
            profile["material choices"][selected["choice"]]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int restoreEquipmentRequest(object player, string location,
    mapping roster, string unitId, mapping originalUnit,
    int originalRevision, mapping originalStorehouse)
{
    int ret = player->setDomainStorehouseInventoryForService(location,
        originalStorehouse);
    roster["units"][unitId] = originalUnit;
    roster["revision"] = originalRevision;

    if (!ret)
    {
        raise_error("Could not roll back troop equipment and storehouse "
            "state.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int equipDomainUnitForPlayer(object player, string location,
    string unitId, string material)
{
    int ret = 0;
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ?
        roster["units"][unitId] : 0;
    mapping profile = mappingp(unit) ?
        getDomainUnitEquipmentProfile(unit["troop type"]) : 0;
    mapping selected = mappingp(profile) ?
        selectedMaterials(profile, material) : 0;
    mapping requirements = mappingp(unit) && mappingp(profile) &&
        mappingp(selected) ?
        equipmentRequirements(profile, selected, to_int(unit["strength"])) :
        0;
    mapping equipment = mappingp(unit) ? unit["equipment"] : 0;

    if (mappingp(selected))
    {
        selected["choice"] = material;
    }

    if (mappingp(selected) && mappingp(equipment) &&
        (equipment["equipment material"] == material ||
            (equipment["weapon material"] == selected["weapon"] &&
                equipment["armor material"] == selected["armor"])))
    {
        ret = 1;
    }
    else if (mappingp(unit) &&
        validEquipmentRequest(player, location, unit, profile, selected,
            requirements))
    {
        mapping statistics = equipmentStatistics(profile, selected);
        mapping storehouse =
            getService("domain")->getDomainStorehouse(player, location);
        mapping originalStorehouse = storehouseRecord(storehouse);
        mapping inventory = mappingp(storehouse["inventory"]) ?
            storehouse["inventory"] + ([]) : ([]);
        mapping originalUnit = unit + ([]);
        int originalRevision = roster["revision"];
        int valid = mappingp(statistics);

        foreach (string item, int quantity in requirements)
        {
            if (valid)
            {
                inventory[item] -= quantity;
                if (inventory[item] == 0)
                {
                    m_delete(inventory, item);
                }
            }
        }
        if (valid)
        {
            storehouse["inventory"] = inventory;
            statistics["equipment material"] = material;
            unit["equipment"] = statistics + ([]);
            unit["equipment modifiers"] = ([
                "attack": statistics["attack"],
                "defense": statistics["defense"]
            ]);
            roster["revision"]++;
            valid = player->setDomainStorehouseInventoryForService(
                location, storehouseRecord(storehouse));
        }
        if (valid)
        {
            mixed failure = catch(
                ret = player->persistPlayerState(({})); nolog);
            if (failure)
            {
                ret = 0;
            }
        }
        if (!ret)
        {
            if (mappingp(statistics))
            {
                restoreEquipmentRequest(player, location, roster, unitId,
                    originalUnit, originalRevision, originalStorehouse);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask float getDomainUnitEquipmentCombatBonus(mapping unit,
    string type)
{
    float ret = 0.0;
    mapping modifiers = mappingp(unit) &&
        mappingp(unit["equipment modifiers"]) ?
        unit["equipment modifiers"] : 0;

    if (mappingp(modifiers) && member(({ "attack", "defense" }), type) > -1 &&
        floatp(modifiers[type]))
    {
        ret = modifiers[type];
    }
    return ret;
}
