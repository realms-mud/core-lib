//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask void transformLayout(mapping building)
{
    string layout = implode(building["layout"], "\n");

    string *buildingList = getIndices(building["components"]);
    foreach(string key in buildingList)
    {
        string *sectionList =
            getIndices(building["components"][key]["sections"]);
        foreach(string section in sectionList)
        {
            layout = regreplace(layout, section,
                building["components"][key]["sections"][section], 1);
        }
    }
    building["layout"] = explode(layout, "\n");
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyLayoutValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key in m_indices(value))
        {
            ret[key] = copyLayoutValue(value[key]);
        }
    }
    else if (pointerp(value))
    {
        ret = ({});
        foreach (mixed entry in value)
        {
            ret += ({ copyLayoutValue(entry) });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string applyIsBuildingBackground(string message,
    string colorConfiguration)
{
    string ret = message;
    string colorReplacement = "";

    switch (colorConfiguration)
    {
        case "3-bit":
        {
            colorReplacement = "\x1b[0;31;1";
            break;
        }
        case "8-bit":
        {
            colorReplacement = "\x1b[0;48;5;52;\\1";
            break;
        }
        case "24-bit":
        {
            colorReplacement = "\x1b[0;48;2;90;0;0;\\1";
            break;
        }
    }

    return 
        regreplace(ret, "\x1b.0;([^m]+)", colorReplacement, 1);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string applyColorToBuilding(mapping component, string key, 
    string colorConfiguration, string charset)
{
    string ret = 0;
    string *colors = getIndices(CastleComponents[key]["colors"]);
       
    ret = component[charset];
    if (sizeof(colors))
    {
        foreach(string color in colors)
        {
            string transformColor =
                member(CastleComponents[key]["colors"][color],
                    colorConfiguration) ?
                    CastleComponents[key]["colors"][color]
                        [colorConfiguration] :
                    "";

            ret = regreplace(ret, color, transformColor, 1);
        }
    }

    ret = member(CastleComponents[key]["colors"]["default"],
        colorConfiguration) ?
        CastleComponents[key]["colors"]["default"][colorConfiguration] +
        ret + "\x1b[0m" : ret;

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *getComponentDetails(mapping component)
{
    string *ret = ({ "" });

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void updateSections(mapping blueprint, string *sections, 
    string key, string component, string highlightComponent,
    string colorConfiguration, string charset)
{
    foreach(string section in sections)
    {
        blueprint[section] = applyColorToBuilding(
                CastleComponents[key]["components"][section] + ([]),
                key, colorConfiguration, charset);

        if (stringp(highlightComponent) && (highlightComponent == component))
        {
            blueprint[section] =
                applyIsBuildingBackground(blueprint[section],
                    colorConfiguration);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getUnbuiltDomain(string type,
    string highlightComponent,
    string colorConfiguration, string charset)
{
    mapping ret = ([]);

    if (stringp(type) && member(CastleBlueprints, type))
    {
        ret = copyLayoutValue(CastleBlueprints[type]);

        string *components = getIndices(ret["components"]);
        foreach(string component in components)
        {
            ret["components"][component]["sections"] = ([]);

            string key = sprintf("unbuilt %s", component);

            updateSections(ret["components"][component]["sections"],
                m_indices(CastleComponents[key]["components"]),
                sprintf("unbuilt %s", component),
                component, highlightComponent, colorConfiguration, charset);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void applyDomainUpgrades(mapping domains, object player, 
    string location, string highlightComponent, string colorConfiguration, 
    string charset)
{
    mapping upgrades = player->getDomainUpgrades(location);

    if (sizeof(upgrades))
    {
        string *upgradeList = getIndices(upgrades);
        foreach(string upgrade in upgradeList)
        {
            string upgradeName = upgrades[upgrade]["name"];

            if (member(CastleComponents, upgradeName))
            {
                updateSections(domains["components"][upgrade]["sections"],
                    m_indices(CastleComponents[upgradeName]["components"]),
                    upgradeName, upgrade, highlightComponent,
                    colorConfiguration, charset);

                domains["components"][upgrade]["constructed"] = 
                    upgrades[upgrade];
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void applyCurrentComponent(mapping domains, string component,
    string highlightComponent, string colorConfiguration, string charset)
{
    if (component && member(CastleComponents, component))
    {
        string upgrade = CastleComponents[component]["type"];

        updateSections(domains["components"][upgrade]["sections"],
            m_indices(CastleComponents[component]["components"]),
            component, upgrade, highlightComponent, colorConfiguration,
            charset);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs mapping getPlayerDomain(object player, string location,
    string type, string highlightComponent, string currentComponent)
{
    string colorConfiguration = player->colorConfiguration();
    string charset = player->charsetConfiguration();

    mapping ret = 
        getUnbuiltDomain(type, highlightComponent, colorConfiguration,
            charset);

    applyDomainUpgrades(ret, player, location, highlightComponent,
        colorConfiguration, charset);

    applyCurrentComponent(ret, currentComponent, highlightComponent,
        colorConfiguration, charset);

    if (sizeof(ret))
    {
        transformLayout(ret);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *getLayout(string component, 
    string colorConfiguration, string charset)
{
    string* ret = ({ });

    if (member(CastleComponents, component))
    {
        string* sections = sort_array(
            m_indices(CastleComponents[component]["components"]),
            (: $1 > $2 :));

        foreach(string section in sections)
        {
            ret += ({ 
                applyColorToBuilding(
                CastleComponents[component]["components"][section] + ([]),
                component, colorConfiguration, charset)
            });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *displayLayout(string component, 
    string colorConfiguration, string charset)
{
    string *ret = getLayout(component, colorConfiguration, charset);

    if (sizeof(ret))
    {
        for (int i = 0; i < sizeof(ret); i++)
        {
            ret[i] = "        " + ret[i] +
                sprintf("%-" + to_string(21 - textWidth(ret[i])) + "s", "");
        }

        ret[0] = regreplace(ret[0], "        ",
            configuration->decorate("Layout: ", "heading", "player domains",
                colorConfiguration));
    }
    return ret;
}

