//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/domain-layout.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string *getComponentInfo(object user, mapping componentData)
{
    string* ret = ({});

    if (member(CastleComponents, componentData["name"]))
    {
        string colorConfiguration = user->colorConfiguration();
        string charset = user->charsetConfiguration();

        mapping construction =
            CastleComponents[componentData["name"]]["construction"] + ([]);

        ret += displayBuildingBenefits(user, componentData, construction,
            colorConfiguration, charset) +
            displayCompletionTime(user, componentData, construction,
                colorConfiguration, charset) +
            displayMaterialsData(user, componentData, construction, 
                colorConfiguration, charset) +
            displayWorkerData(user, componentData, construction,
                colorConfiguration, charset);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canCreateBuilding(object user, string location,
    mapping componentData)
{
    return this_object()->canBuildComponent(user, location,
        componentData["type"], componentData["name"], componentData);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addConstructionMaterialOptions(mapping output,
    mapping construction, mapping componentData)
{
    string* sections = getIndices(construction);
    foreach(string section in sections)
    {
        string name = generateTitle(section);
        if (textWidth(name) > 23)
        {
            name = name[0..19] + "...";
        }
        output[to_string(sizeof(output) + 1)] = ([
            "name": sprintf("%-23s", name),
            "description": sprintf("This option lets you select the type "
                "of %s you will be constructing for your %s\n",
                section, componentData["name"]),
            "type": section,
            "canShow": 1,
            "selected": 1,
            "details": construction,
            "previous selections": member(componentData,
                "selected sections") ?
                componentData["selected sections"] : ([ ])
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addConstructionActionOptions(mapping output,
    object user, string location, mapping componentData)
{
    mapping construction = CastleComponents[componentData["name"]] + ([]);
    output[to_string(sizeof(output) + 1)] = ([
        "name": sprintf("%-23s", "Select Workers"),
        "type": "workers",
        "data": (member(construction["construction"], "workers") ?
            construction : ([])),
        "description": "This option lets you select workers for the building "
            "project.\n",
        "canShow": 1
    ]);

    output[to_string(sizeof(output) + 1)] = ([
        "name": sprintf("%-23s", "Create Building"),
        "type": "create",
        "description": "This option lets you begin work on the building "
            "project.\n",
        "is disabled": !canCreateBuilding(user, location, componentData),
        "canShow": 1
    ]);

    output[to_string(sizeof(output) + 1)] = ([
        "name":sprintf("%-23s", "Exit Building Menu"),
        "type": "exit",
        "description": "This option lets you exit the building "
            "projects menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getConstructionOptions(object user, string location,
    mapping componentData)
{
    mapping ret = ([]);
    mapping construction = CastleComponents[
        componentData["name"]]["construction"]["materials"] + ([]);

    addConstructionMaterialOptions(ret, construction, componentData);
    addConstructionActionOptions(ret, user, location, componentData);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *getComponentFirstSection(object user,
    mapping playerDomain, string *details)
{
    int sectionSize = sizeof(details) + 1;
    if (sectionSize < 22)
    {
        sectionSize = 22;
    }
    string *firstSection = playerDomain["layout"][0..sectionSize];
    int firstSectionSize = sizeof(firstSection);

    int size;
    string *extraData = ({});
    for (int i = 0; i < firstSectionSize; i++)
    {
        extraData += ({ sprintf("%s%s",
            sizeof(details) > i ? details[i] : sprintf("%29s", ""),
            firstSection[i]) });
        size = i;
    }

    for (int i = firstSectionSize; i < sizeof(details); i++)
    {
        extraData += ({ details[i] });
    }

    extraData += ({ configuration->decorate(
            sprintf("%-29s", "Select building options for:"),
            "heading", "player domains", user->colorConfiguration()) +
            ((sizeof(playerDomain["layout"]) > (size + 1)) ?
                playerDomain["layout"][size + 1] : "")
    });
    return extraData;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addComponentLayoutPanels(mapping output,
    mapping playerDomain, string *firstSection, int firstSectionSize)
{
    int count = 1;
    foreach(string key in getIndices(output))
    {
        if (mappingp(output[key]))
        {
            output[key]["layout panel"] =
                (sizeof(playerDomain["layout"]) >
                    (count + firstSectionSize)) ?
                playerDomain["layout"][count + firstSectionSize] : "";

            if (firstSection)
            {
                output[key]["first section"] = firstSection;
                firstSection = 0;
            }
        }
        count++;
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getBuildComponentMenu(object user, string location,
    mapping componentData)
{
    mapping ret = ([]);

    string domainType = user->getDomainType(location);

    mapping playerDomain = getPlayerDomain(user, location, domainType,
        componentData["type"]);

    if (objectp(user) && member(componentData, "name") && 
        member(CastleComponents, componentData["name"]) &&
        stringp(domainType) && sizeof(playerDomain))
    {
        string *details = getComponentInfo(user, componentData);
        string *firstSection =
            getComponentFirstSection(user, playerDomain, details);
        int firstSectionSize = sizeof(playerDomain["layout"][0..
            (sizeof(details) < 21 ? 22 : sizeof(details) + 1)]);

        ret = getConstructionOptions(user, location, componentData);
        addComponentLayoutPanels(ret, playerDomain, firstSection,
            firstSectionSize);
    }

    return ret;
}
