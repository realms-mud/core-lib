//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-management-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string findTagForSlot(string upperSlot, string *layoutLines)
{
    string tag = 0;
    foreach (string line in layoutLines)
    {
        int pos = strstr(line, upperSlot);
        if (pos >= 0)
        {
            int end = pos + sizeof(upperSlot);
            while (end < sizeof(line) &&
                ((line[end] >= 'A' && line[end] <= 'Z') ||
                 (line[end] >= '0' && line[end] <= '9') ||
                 line[end] == '_'))
            {
                end++;
            }
            tag = line[pos..end - 1];
            break;
        }
    }
    return tag;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string renderSlotDisplay(string componentName, int tagWidth,
    string colorConfig, object configService)
{
    string displayStr;
    int isBuilt = 0;
    if (stringp(componentName))
    {
        string tmp = "";
        int matches = sscanf(componentName, "unbuilt %s", tmp);
        isBuilt = matches != 1;
    }
    if (isBuilt)
    {
        mapping data = getService("vehicle")->queryComponent(componentName);
        string name = mappingp(data) && member(data, "display name") ?
            data["display name"] : componentName;
        if (sizeof(name) > tagWidth)
        {
            name = name[0..(tagWidth - 1)];
        }
        displayStr = configService->decorate(
            sprintf("%-*s", tagWidth, name),
            "choice enabled", "selector", colorConfig);
    }
    else
    {
        string fill = "";
        for (int index = 0; index < tagWidth; index++)
        {
            fill += ".";
        }
        displayStr = configService->decorate(fill,
            "choice disabled", "selector", colorConfig);
    }
    return displayStr;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *buildLayoutFromBlueprint(object user,
    object vehicle, mapping blueprint)
{
    string colorConfig = user->colorConfiguration();
    object configService = getService("configuration");
    string *layoutTemplate = blueprint["layout"];
    string layout = implode(layoutTemplate, "\n");
    mapping slots = blueprint["slots"] || ([]);
    mapping components = vehicle->getComponents();
    string *slotNames = sort_array(m_indices(slots),
        (: sizeof($2) - sizeof($1) :));
    foreach (string slot in slotNames)
    {
        string tag = findTagForSlot(upper_case(slot), layoutTemplate);
        if (stringp(tag) && sizeof(tag))
        {
            string component = member(components, slot) &&
                stringp(components[slot]) ? components[slot] : 0;
            string display = renderSlotDisplay(component, sizeof(tag),
                colorConfig, configService);
            layout = regreplace(layout, tag, display, 1);
        }
    }
    return explode(layout, "\n");
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *getVehicleLayout(object user, object vehicle)
{
    string *ret = ({});
    if (objectp(user) && objectp(vehicle))
    {
        string type = vehicle->query("vehicle type");
        mapping blueprint =
            getService("vehicle")->queryVehicleBlueprint(type);
        if (sizeof(blueprint) && member(blueprint, "layout"))
        {
            ret = buildLayoutFromBlueprint(user, vehicle, blueprint);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string formatComponentStats(mapping component,
    string colorConfig, object configService)
{
    string ret = "";
    if (member(component, "structure"))
    {
        ret += configService->decorate(
            sprintf("  Structure: %d\n", component["structure"]),
            "details", "selector", colorConfig);
    }
    if (member(component, "protection"))
    {
        ret += configService->decorate(
            sprintf("  Protection: %d\n", component["protection"]),
            "details", "selector", colorConfig);
    }
    if (member(component, "weight"))
    {
        ret += configService->decorate(
            sprintf("  Weight: %d\n", component["weight"]),
            "details", "selector", colorConfig);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string selectedConstructionMaterial(
    mapping constructionData, string section)
{
    string ret = "";
    if (mappingp(constructionData) &&
        member(constructionData, "selected materials") &&
        member(constructionData["selected materials"], section))
    {
        ret = sprintf(" [%s]",
            constructionData["selected materials"][section]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string formatConstructionMaterials(mapping construction,
    mapping constructionData, string colorConfig, object configService)
{
    string ret = "";
    if (member(construction, "materials"))
    {
        ret += configService->decorate("  Required Materials:\n",
            "heading", "player domains", colorConfig);
        foreach (string section, mapping materials
            in construction["materials"])
        {
            string list = "";
            foreach (string material, int quantity in materials)
            {
                list += (list != "" ? ", " : "") +
                    sprintf("%s: %d", material, quantity);
            }
            string selected = selectedConstructionMaterial(
                constructionData, section);
            ret += configService->decorate(
                sprintf("    %s (%s)%s\n", capitalize(section), list,
                    selected),
                "details", "selector", colorConfig);
        }
    }
    return ret;
}

private nomask int constructionWorkerCount(mapping constructionData,
    string workerType)
{
    int ret = 0;
    if (mappingp(constructionData) &&
        member(constructionData, "assigned workers") &&
        member(constructionData["assigned workers"], workerType))
    {
        mixed workers = constructionData["assigned workers"][workerType];
        ret = pointerp(workers) ? sizeof(workers) :
            (intp(workers) ? workers : 0);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string formatConstructionWorkers(mapping construction,
    mapping constructionData, string colorConfig, object configService)
{
    string ret = "";
    if (member(construction, "workers"))
    {
        ret += configService->decorate("  Required Workers:\n",
            "heading", "player domains", colorConfig);
        foreach (string workerType, int quantity in construction["workers"])
        {
            int assigned = constructionWorkerCount(constructionData,
                workerType);
            ret += configService->decorate(
                sprintf("    %s: %d needed (%d assigned)\n",
                    capitalize(workerType), quantity, assigned),
                "details", "selector", colorConfig);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string buildConstructionInfo(string componentName,
    mapping component, mapping constructionData, string colorConfig,
    object configService)
{
    string displayName = member(component, "display name") ?
        component["display name"] : componentName;
    string ret = configService->decorate(
        sprintf("Component: %s\n", displayName),
        "field header", "player domains", colorConfig);
    ret += formatComponentStats(component, colorConfig, configService);
    if (member(component, "construction"))
    {
        mapping construction = component["construction"];
        if (member(construction, "duration"))
        {
            ret += configService->decorate(
                sprintf("  Build Time: %d\n", construction["duration"]),
                "details", "selector", colorConfig);
        }
        ret += formatConstructionMaterials(construction, constructionData,
            colorConfig, configService);
        ret += formatConstructionWorkers(construction, constructionData,
            colorConfig, configService);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getVehicleConstructionInfo(object user,
    string componentName, mapping constructionData)
{
    string ret = "";
    if (objectp(user) && stringp(componentName))
    {
        string colorConfig = user->colorConfiguration();
        object configService = getService("configuration");
        mapping component =
            getService("vehicle")->queryComponent(componentName);
        if (sizeof(component))
        {
            ret = buildConstructionInfo(componentName, component,
                constructionData, colorConfig, configService);
        }
    }
    return ret;
}
