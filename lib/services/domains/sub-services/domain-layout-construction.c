//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/domain-layout-blueprints.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int getSectionDurations(mapping sections)
{
    int ret = 0;
    string *sectionList = getIndices(sections);

    foreach(string section in sectionList)
    {
        if (member(sections[section], "selection") &&
            member(BuildingComponents, sections[section]["selection"]) &&
            member(BuildingComponents[sections[section]["selection"]],
                "added duration"))
        {
            ret += BuildingComponents[sections[section]["selection"]]
                ["added duration"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int getWorkerDurations(int initialValue, mapping workers)
{
    float multiplier = 0.0;
    int numWorkers = 0;

    foreach(string workerType in getIndices(workers))
    {
        foreach(string worker in getIndices(workers[workerType]))
        {
            mapping workerData = workers[workerType][worker];
            if (member(workerData, "benefits") &&
                member(workerData["benefits"], "duration"))
            {
                numWorkers++;
                multiplier -= to_float(workerData["benefits"]["duration"]);
            }
        }
    }
    return to_int(initialValue * (100.0 + (multiplier /
        (numWorkers ? numWorkers : 1))) / 100.0);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getConstructionDuration(mapping componentData,
    mapping constructionData)
{
    int ret = 0;

    if (!mappingp(constructionData) ||
        !intp(constructionData["duration"]) ||
        constructionData["duration"] < 0)
    {
        raise_error("Domain construction: a non-negative duration is "
            "required.\n");
    }

    ret = constructionData["duration"];
    if (mappingp(componentData))
    {
        if (member(componentData, "selected sections"))
        {
            if (!mappingp(componentData["selected sections"]))
            {
                raise_error("Domain construction: selected sections must "
                    "be a mapping.\n");
            }
            ret += getSectionDurations(componentData["selected sections"]);
        }

        if (member(componentData, "assigned workers"))
        {
            if (!mappingp(componentData["assigned workers"]))
            {
                raise_error("Domain construction: assigned workers must "
                    "be a mapping.\n");
            }
            ret = getWorkerDurations(ret, componentData["assigned workers"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *displayCompletionTime(object user,
    mapping componentData, mapping constructionData,
    string colorConfiguration, string charset)
{
    int completionTime = getConstructionDuration(componentData,
        constructionData);

    return ({
        configuration->decorate("Completion time: ", "heading",
            "player domains", colorConfiguration) +
        configuration->decorate(sprintf("%-12d", completionTime),
            "value", "player domains", colorConfiguration),
        configuration->decorate(sprintf("%-29s", ""), "heading",
            "player domains", colorConfiguration)
    });
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *displayMaterialsData(object user,
    mapping componentData, mapping constructionData,
    string colorConfiguration, string charset)
{
    string *ret = ({});

    foreach(string material in getIndices(constructionData["materials"]))
    {
        string selection = configuration->decorate(
            sprintf("    %-25s", "<select>"), "selection needed",
            "player domains", colorConfiguration);

        if (member(componentData, "selected sections") &&
            member(componentData["selected sections"], material))
        {
            selection =
                componentData["selected sections"][material]["selection"];
            if (sizeof(selection) > 25)
            {
                selection = selection[0..21] + "...";
            }
            selection = configuration->decorate(
                sprintf("    %-25s", selection), "value",
                "player domains", colorConfiguration);
        }
        ret += ({
            configuration->decorate(
                sprintf("%-29s", generateTitle(material) + ": "),
                "heading", "player domains", colorConfiguration),
            selection
        });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *displayWorkerData(object user, mapping workerData,
    mapping constructionData, string colorConfiguration, string charset)
{
    string *ret = ({
        configuration->decorate(sprintf("%-29s", ""), "heading",
            "player domains", colorConfiguration),
        configuration->decorate(sprintf("%-29s", "Needed workers:"),
            "heading", "player domains", colorConfiguration)
    });

    foreach(string worker in getIndices(constructionData["workers"]))
    {
        int currentNumber = (mappingp(workerData) &&
            member(workerData, "assigned workers") &&
            mappingp(workerData["assigned workers"]) &&
            member(workerData["assigned workers"], worker)) ?
            sizeof(workerData["assigned workers"][worker]) : 0;
        int totalNeeded = constructionData["workers"][worker];

        ret += ({
            configuration->decorate(
                sprintf("    %-17s - ", generateTitle(worker)),
                "worker", "player domains", colorConfiguration) +
            configuration->decorate(sprintf("%2d", currentNumber),
                (currentNumber >= totalNeeded) ? "value" : "incomplete",
                "player domains", colorConfiguration) +
            configuration->decorate("/", currentNumber,
                "heading", "player domains", colorConfiguration) +
            configuration->decorate(sprintf("%-2d", totalNeeded),
                "total", "player domains", colorConfiguration)
        });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping aggregateUnitList(mapping constructionData,
    mapping componentData)
{
    mapping units = ([]);

    foreach(string material in m_indices(constructionData["materials"]))
    {
        if (member(componentData, "selected sections") &&
            member(componentData["selected sections"], material) &&
            member(BuildingComponents,
                componentData["selected sections"][material]["selection"]))
        {
            string key =
                componentData["selected sections"][material]["selection"];

            if (member(BuildingComponents[key], "default units"))
            {
                foreach(string unit in
                    getIndices(BuildingComponents[key]["default units"]))
                {
                    if (!member(units, unit))
                    {
                        units[unit] = 0;
                    }
                    units[unit] +=
                        BuildingComponents[key]["default units"][unit];
                }
            }
            if (member(BuildingComponents[key], "henchmen"))
            {
                foreach(string unit in
                    getIndices(BuildingComponents[key]["henchmen"]))
                {
                    if (!member(units, "henchman"))
                    {
                        units["henchman"] = 0;
                    }
                    units["henchman"] +=
                        BuildingComponents[key]["henchmen"][unit];
                }
            }
        }
    }
    return units;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping aggregateBonuses(mapping constructionData,
    mapping componentData)
{
    mapping bonuses = ([]);
    string *bonusTypes = ({ "structure", "defend ground attack",
        "defend air attack", "ground attack", "air attack" });

    foreach(string material in getIndices(constructionData["materials"]))
    {
        if (member(componentData, "selected sections") &&
            member(componentData["selected sections"], material) &&
            member(BuildingComponents,
                componentData["selected sections"][material]["selection"]))
        {
            string key =
                componentData["selected sections"][material]["selection"];

            foreach(string bonus in bonusTypes)
            {
                if (member(BuildingComponents[key], bonus))
                {
                    bonuses[bonus] += BuildingComponents[key][bonus];
                }
            }
        }
    }
    return bonuses;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string formatUnitRow(string unit, int count,
    string layout, int componentSize, string colorConfiguration)
{
    string unitName = pluralizeValue(unit);
    if (sizeof(unitName) > (15 + componentSize))
    {
        unitName = unitName[0..(11 + componentSize)] + "...";
    }

    return layout +
        configuration->decorate(sprintf("%3d ", count),
            "selected", "player domains", colorConfiguration) +
        configuration->decorate(
            sprintf("%-" + to_string(16 - componentSize) + "s", unitName),
            "value", "player domains", colorConfiguration);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int getComponentSize(mapping componentData)
{
    string name = componentData["name"];
    string *sections =
        m_indices(CastleComponents[name]["components"]);

    return 9 - textWidth(
        CastleComponents[name]["components"][sections[0]]["ascii"]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *formatUnitRows(string *layout, mapping units,
    int componentSize, string colorConfiguration)
{
    string *ret = ({
        configuration->decorate(sprintf("%-9s %-19s", "Layout:", "Units:"),
            "heading", "player domains", colorConfiguration)
    });
    string *unitList = getIndices(units);
    int offset = 0;

    foreach(string unit in unitList)
    {
        string rowLayout = (sizeof(layout) > offset) ? layout[offset] :
            sprintf("%-" + to_string(9 + componentSize) + "s", "");
        ret += ({ formatUnitRow(unit, units[unit], rowLayout, componentSize,
            colorConfiguration) });
        offset++;
    }

    if (sizeof(ret) <= sizeof(layout))
    {
        for (int i = offset; i < sizeof(layout); i++)
        {
            ret += ({ layout[i] +
                sprintf("%-" + to_string(29 - textWidth(layout[i])) + "s",
                    "") });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *formatUnits(string *layout, mapping componentData,
    mapping constructionData, string colorConfiguration, string charset)
{
    mapping units = aggregateUnitList(constructionData, componentData);
    string *ret = ({
        configuration->decorate(sprintf("%-29s", "Layout:"),
            "heading", "player domains", colorConfiguration)
    });

    if (sizeof(units))
    {
        ret = formatUnitRows(layout, units, getComponentSize(componentData),
            colorConfiguration);
    }
    else if (sizeof(ret) <= sizeof(layout))
    {
        for (int i = 0; i < sizeof(layout); i++)
        {
            ret += ({ layout[i] +
                sprintf("%-" + to_string(29 - textWidth(layout[i])) + "s",
                    "") });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *formatBonuses(mapping componentData,
    mapping constructionData, string colorConfiguration, string charset)
{
    string *ret = ({});
    mapping bonuses = aggregateBonuses(constructionData, componentData);

    if (sizeof(bonuses))
    {
        ret += ({
            configuration->decorate(sprintf("%-29s", "Effects:"),
                "heading", "player domains", colorConfiguration)
        });

        foreach(string bonus in getIndices(bonuses))
        {
            ret += ({
                configuration->decorate(sprintf("+%-3d", bonuses[bonus]),
                    "selected", "player domains", colorConfiguration) +
                configuration->decorate(sprintf(" to %-21s", bonus),
                    "value", "player domains", colorConfiguration)
            });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *displayBuildingBenefits(object user,
    mapping componentData, mapping constructionData,
    string colorConfiguration, string charset)
{
    string *layout = getLayout(componentData["name"], colorConfiguration,
        charset);
    string *ret = formatUnits(layout, componentData, constructionData,
        colorConfiguration, charset);

    ret += formatBonuses(componentData, constructionData,
        colorConfiguration, charset);

    return ret;
}
