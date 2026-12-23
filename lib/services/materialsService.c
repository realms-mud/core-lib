//*****************************************************************************
// Class: materialsService
// File Name: materialsService.c
//
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//
//*****************************************************************************
#include "/lib/services/materials/components/core.c"
#include "/lib/services/materials/components/armor-statistics.c"
#include "/lib/services/materials/components/blueprints.c"
#include "/lib/services/materials/components/combat-properties.c"
#include "/lib/services/materials/components/enchantments.c"
#include "/lib/services/materials/components/general-properties.c"
#include "/lib/services/materials/components/generate-component.c"
#include "/lib/services/materials/components/generate-random-item.c"
#include "/lib/services/materials/components/item-statistics.c"
#include "/lib/services/materials/components/locations.c"
#include "/lib/services/materials/components/random-material.c"
#include "/lib/services/materials/components/vehicle-statistics.c"
#include "/lib/services/materials/components/weapon-statistics.c"

/////////////////////////////////////////////////////////////////////////////
public string *getTypes(string type, object user)
{
    string *types = ({ type });
    if ((type == "metal") && user->isResearched("/lib/instances/research/crafting/materials/useCrystalsAsMetal.c"))
    {
        types += ({ "crystal" });
    }
    else if (type == "stone")
    {
        if (user->isResearched("/lib/instances/research/crafting/materials/useCrystalsAsStone.c"))
        {
            types += ({ "crystal" });
        }

        if (user->isResearched("/lib/instances/research/crafting/materials/useClaysAsStone.c"))
        {
            types += ({ "clay" });
        }
    }

    return types;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getMaterialData(string materialName)
{
    if (isValidMaterial(materialName))
    {
        return materials[materialName] + ([]);
    }
    return ([]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *getMaterialsByClass(string materialClass)
{
    string *ret = ({});

    if (stringp(materialClass))
    {
        foreach (string material in m_indices(materials))
        {
            if (isValidMaterial(material) &&
                materials[material]["class"] == materialClass)
            {
                ret += ({ material });
            }
        }
        ret = sort_array(ret, (: $1 < $2 :));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getBlueprintCraftingMaterials(string blueprint)
{
    mapping ret = ([]);
    mapping recipe = 0;

    if (isValidWeaponBlueprint(blueprint))
    {
        recipe = weaponBlueprints[blueprint]["crafting materials"];
    }
    else if (isValidArmorBlueprint(blueprint))
    {
        recipe = armorBlueprints[blueprint]["crafting materials"];
    }

    if (mappingp(recipe))
    {
        foreach (string component, mixed componentMaterials in recipe)
        {
            if (intp(componentMaterials))
            {
                ret[component] = componentMaterials;
            }
            else if (mappingp(componentMaterials))
            {
                foreach (string materialClass, int quantity
                    in componentMaterials)
                {
                    ret[materialClass] = intp(ret[materialClass]) ?
                        ret[materialClass] + quantity : quantity;
                }
            }
        }
    }
    return ret;
}
