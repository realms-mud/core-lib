//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

private mapping tradingItems = ([
    "metal": ({
        "/lib/instances/items/materials/metal/",
        "/lib/instances/items/materials/metal-ores/",
    }),
    "wood": ({
        "/lib/instances/items/materials/wood/",
    }),
    "clay": ({
        "/lib/instances/items/materials/clay/",
    }),
    "stone": ({
        "/lib/instances/items/materials/stone/",
    }),
    "leather": ({
        "/lib/instances/items/materials/leather/",
    }),
    "textile": ({
        "/lib/instances/items/materials/textile/",
    }),
    "trophy materials": ({
        "/lib/instances/items/materials/plumage/",
        "/lib/instances/items/materials/skeletal/",
    }),
    "food": ({
        "/lib/instances/items/food/bread/",
        "/lib/instances/items/food/plants/fruit/",
        "/lib/instances/items/food/plants/greens/",
        "/lib/instances/items/food/plants/legumes/",
        "/lib/instances/items/food/plants/nuts/",
        "/lib/instances/items/food/plants/roots/",
        "/lib/instances/items/food/plants/stems/",
    }),
    "grain": ({
        "/lib/instances/items/food/plants/grains/",
    }),
    "spices": ({
        "/lib/instances/items/food/plants/herbs/",
        "/lib/instances/items/food/plants/fruit/black-peppercorn.c",
        "/lib/instances/items/food/plants/fruit/long-pepper.c",
        "/lib/instances/items/food/plants/fruit/cayenne-pepper.c",
        "/lib/instances/items/food/plants/fruit/dragon-pepper.c",
        "/lib/instances/items/food/plants/fruit/serrano-pepper.c",
        "/lib/instances/items/food/plants/fruit/red-chili-pepper.c",
        "/lib/instances/items/food/plants/fruit/green-chili-pepper.c",
        "/lib/instances/items/food/plants/fruit/tabasco-pepper.c",
        "/lib/instances/items/food/plants/fruit/jalapeno-pepper.c",
        "/lib/instances/items/food/plants/fruit/habanero-pepper.c",
        "/lib/instances/items/food/plants/fruit/birds-eye-chili.c",
        "/lib/instances/items/food/salt.c",
        "/lib/instances/items/food/plants/roots/black-garlic.c",
        "/lib/instances/items/food/plants/roots/ginger.c",
        "/lib/instances/items/food/plants/roots/garlic.c",
        "/lib/instances/items/food/plants/roots/red-garlic.c",
        "/lib/instances/items/food/plants/roots/silverskin-garlic.c",
        "/lib/instances/items/food/plants/roots/wild-garlic.c",
    }),
    "weapons": ({
        "/lib/instances/items/weapons/swords/",
        "/lib/instances/items/weapons/axes/",
        "/lib/instances/items/weapons/bows/",
        "/lib/instances/items/weapons/staffs/",
        "/lib/instances/items/weapons/daggers/",
        "/lib/instances/items/weapons/maces/",
        "/lib/instances/items/weapons/pole-arms/",
        "/lib/instances/items/weapons/thrown/",
        "/lib/instances/items/weapons/slings/",
        "/lib/instances/items/weapons/hammers/",
        "/lib/instances/items/weapons/shields/",
        "/lib/instances/items/weapons/crossbows/",
        "/lib/instances/items/weapons/ammunition/",
        "/lib/instances/items/weapons/flails/",
    }),
    "armor": ({
        "/lib/instances/items/armor/light-armor/",
        "/lib/instances/items/armor/medium-armor/",
        "/lib/instances/items/armor/heavy-armor/",
        "/lib/instances/items/armor/accessories/coif.c",
        "/lib/instances/items/armor/accessories/helmet.c",
        "/lib/instances/items/armor/accessories/gauntlets.c",
        "/lib/instances/items/armor/accessories/sabaton.c",
        "/lib/instances/items/armor/accessories/helm.c",
    }),
    "crystals": ({
        "/lib/instances/items/materials/crystal/",
    }),
    "jewelry": ({
        "/lib/instances/items/armor/accessories/amulet.c",
        "/lib/instances/items/armor/accessories/ring.c",
        "/lib/instances/items/armor/accessories/bracers.c",
        "/lib/instances/items/armor/accessories/circlet.c",
        "/lib/instances/items/armor/accessories/necklace.c",
        "/lib/instances/items/armor/accessories/tiara.c",
        "/lib/instances/items/armor/accessories/crown.c",
        "/lib/instances/items/armor/accessories/diadem.c",
    }),
    "clothing": ({
        "/lib/instances/items/armor/clothing/",
        "/lib/instances/items/armor/accessories/belt.c",
        "/lib/instances/items/armor/accessories/boots.c",
        "/lib/instances/items/armor/accessories/gloves.c",
        "/lib/instances/items/armor/accessories/hat.c",
        "/lib/instances/items/armor/accessories/sandals.c",
        "/lib/instances/items/armor/accessories/sash.c",
        "/lib/instances/items/armor/accessories/shoes.c",
    }),
    "potions": ({
        "/lib/instances/items/potions/",
    }),
    "musical instruments": ({
        "/lib/instances/items/instruments/brass/",
        "/lib/instances/items/instruments/woodwind/",
        "/lib/instances/items/instruments/strings/",
        "/lib/instances/items/instruments/percussion/",
    }),
    "beer": ({
        "/lib/instances/items/drinks/beer/",
    }),
    "books": ({
        "/lib/instances/items/books/",
    }),
]);

private mapping cachedTradingCategories = ([]);

/////////////////////////////////////////////////////////////////////////////
public string *getTradingTypes()
{
    return m_indices(tradingItems);
}

/////////////////////////////////////////////////////////////////////////////
public string *getItemListForType(string itemType)
{
    string *ret = ({});
    if (member(tradingItems, itemType))
    {
        foreach (string itemPath in tradingItems[itemType])
        {
            if (sizeof(regexp(({ itemPath }), "^.*[.]c$")) &&
                file_size(itemPath) > 0)
            {
                ret += ({ itemPath });
            }
            else
            {
                ret += get_dir(itemPath + "*.c", 0x10);
            }
        }
    }
    else
    {
        raise_error(sprintf("tradingService.c: Invalid trading type '%s'.\n",
            itemType));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string *getTradingCategoriesForItem(string itemPath)
{
    string *ret = ({});
    if (stringp(itemPath) && sizeof(itemPath))
    {
        string canonicalPath = lower_case(itemPath);
        int cloneSuffix = strstr(canonicalPath, "#");
        if (cloneSuffix >= 0)
        {
            canonicalPath = canonicalPath[0..cloneSuffix - 1];
        }

        if (member(cachedTradingCategories, canonicalPath))
        {
            ret = cachedTradingCategories[canonicalPath] + ({});
        }
        else
        {
            foreach (string itemType in getTradingTypes())
            {
                if (member(getItemListForType(itemType), canonicalPath) > -1)
                {
                    ret += ({ itemType });
                }
            }
            ret = sort_array(ret, (: $1 > $2 :));
            cachedTradingCategories[canonicalPath] = ret + ({});
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string *getAllTradingItems()
{
    string *ret = ({});
    foreach (string type in this_object()->getTradingTypes())
    {
        ret += this_object()->getItemListForType(type);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int isValidTradingItem(mixed items)
{
    string *allItems = this_object()->getAllTradingItems();
    int ret = 0;
    if (stringp(items))
    {
        ret = member(allItems, items) != -1;
    }
    else if (pointerp(items) && sizeof(items) && stringp(items[0]))
    {
        ret = !sizeof(filter(items, (: member(allItems, $1) == -1 :)));
    }
    else if (pointerp(items) && sizeof(items) && objectp(items[0]))
    {
        items = map(items, (: object_name($1) :));
        ret = !sizeof(filter(items,
            (: member(allItems, sprintf("%s.c", $1)) == -1 :)));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int calculateWarehouseUsed(mapping warehouse)
{
    int ret = 0;
    if (mappingp(warehouse) && mappingp(warehouse["inventory"]))
    {
        foreach (string item in m_indices(warehouse["inventory"]))
        {
            ret += warehouse["inventory"][item];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string formatTradingMessage(string message, string messageType,
    object player)
{
    string ret = message;
    object config = getService("configuration");
    string color = player->colorConfiguration();
    if (messageType == "success")
        ret = config->decorate(message, "success", "quests", color);
    else if (messageType == "failure")
        ret = config->decorate(message, "failure", "selector", color);
    else if (messageType == "warning")
        ret = config->decorate(message, "warning", "selector", color);
    else if (messageType == "info")
        ret = config->decorate(message, "description", "selector", color);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int isValidTradeItem(string itemPath)
{
    int ret = 0;
    if (stringp(itemPath) && sizeof(itemPath))
    {
        ret = member(this_object()->getAllTradingItems(), itemPath) > -1;
        if (!ret && file_size(itemPath) > 0)
        {
            object item = load_object(itemPath);
            ret = objectp(item) && item->query("value") > 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getTradeRouteTypes()
{
    return ([
        "maritime": ([
            "description": "Travel by sea using ships",
            "base danger": 15,
            "weather factor": 1.2,
            "capacity bonus": 1.5
        ]),
        "overland": ([
            "description": "Travel by land using wagons",
            "base danger": 25,
            "weather factor": 1.0,
            "capacity bonus": 1.0
        ]),
        "river": ([
            "description": "Travel by river using barges",
            "base danger": 10,
            "weather factor": 0.8,
            "capacity bonus": 1.3
        ])
    ]);
}
