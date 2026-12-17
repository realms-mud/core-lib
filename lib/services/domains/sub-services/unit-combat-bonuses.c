//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/units.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string combatBonusMethod(string type)
{
    string ret = 0;

    switch(type)
    {
        case "attack":
        {
            ret = "AttackBonus";
            break;
        }
        case "defense":
        {
            ret = "DefenseBonus";
            break;
        }
        case "damage":
        {
            ret = "DamageBonus";
            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask float getLivingBonus(object living, string type)
{
    float ret = 0.0;
    string bonusMethod = combatBonusMethod(type);

    if (objectp(living) && stringp(bonusMethod) &&
        function_exists("has", living))
    {
        string *servicesToCheck = ({
            "races", "guilds", "research", "traits", "background"
        });

        foreach(string serviceName in servicesToCheck)
        {
            string method = sprintf("%sBonusTo", serviceName);

            if (living->has(serviceName) &&
                function_exists(method, living))
            {
                ret += call_other(living, method, bonusMethod);
            }
        }
        // Unit combat treats the existing flat bonus values as percentages.
        ret /= 100.0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask float getOwnerCombatBonus(object owner, string type)
{
    float ret = getLivingBonus(owner, type);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask float getDomainUnitCommanderBonusForPlayer(object player,
    string location, mapping unit, string type)
{
    object commander = call_other(this_object(),
        "getAssignedDomainUnitCommanderForPlayer", player, location, unit);
    return getLivingBonus(commander, type);
}

/////////////////////////////////////////////////////////////////////////////
private nomask float getCommanderBonus(object unit, string type)
{
    float ret = 0.0;

    if (objectp(unit) && function_exists("query", unit))
    {
        ret = getLivingBonus(unit->query("unit commander"), type);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask float getOwnerBonus(object unit, string type)
{
    float ret = 0.0;

    if (objectp(unit) && function_exists("query", unit))
    {
        ret = getLivingBonus(unit->query("unit owner"), type);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask float getDefenseBonus(object unit, object target)
{
    return 1.0 + getCommanderBonus(unit, "defense") +
        getOwnerBonus(unit, "defense") -
        getCommanderBonus(target, "defense") -
        getOwnerBonus(target, "defense");
}

/////////////////////////////////////////////////////////////////////////////
public nomask float getAttackBonus(object unit, object target)
{
    return 1.0 + getCommanderBonus(unit, "attack") +
        getOwnerBonus(unit, "attack") -
        getCommanderBonus(target, "attack") -
        getOwnerBonus(target, "attack");
}

/////////////////////////////////////////////////////////////////////////////
public nomask float getDamageBonus(object unit, object target)
{
    return 1.0 + getCommanderBonus(unit, "damage") +
        getOwnerBonus(unit, "damage") -
        getCommanderBonus(target, "damage") -
        getOwnerBonus(target, "damage");
}

/////////////////////////////////////////////////////////////////////////////
public nomask float getHealthBonus(object unit, object target)
{
    // Character hit-point bonuses are absolute values, not unit-health
    // percentages. No matching percentage-based unit bonus API exists.
    return 1.0 + getCommanderBonus(unit, "health") +
        getOwnerBonus(unit, "health") -
        getCommanderBonus(target, "health") -
        getOwnerBonus(target, "health");
}
