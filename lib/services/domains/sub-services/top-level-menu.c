//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask mapping topLevelDomainMenuOption(object user, string name,
    string description, string selector, string research, string skill)
{
    return ([
        "name": name,
        "description": description,
        "selector": selector,
        "selector file": sprintf(DomainSelectorBase, selector),
        "canShow": user->canApplyResearchBonus(research, skill)
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTopLevelDomainMenu(object user)
{
    mapping ret = ([]);
    ret["1"] = topLevelDomainMenuOption(user, "Administration Projects",
        "This option lets you administer to your realm - "
            "be it the taxation of your subjects or the assigning of "
            "workers to the various projects in your domain.\n",
        "administration",
        "/lib/instances/research/domains/"
            "administration/basicAdministration.c",
        "diplomacy");
    ret["2"] = topLevelDomainMenuOption(user, "Building Projects",
        "This option lets you build large projects in your realm.\n",
        "build",
        "/lib/instances/research/domains/construction/basicBuilding.c",
        "carpentry");
    ret["3"] = topLevelDomainMenuOption(user, "Resources and Holdings",
        "This option lets you increase your holdings, prospect for "
            "new resources, and manage resources in your domain.\n",
        "improvement",
        "/lib/instances/research/domains/holdings/basicHoldings.c",
        "engineering");
    ret["4"] = topLevelDomainMenuOption(user, "Hire New Henchmen",
        "This option lets you hire henchmen that can be used to "
            "perform tasks within your domain.\n",
        "hiring",
        "/lib/instances/research/domains/hiring/basicHiring.c",
        "persuasion");
    ret["5"] = topLevelDomainMenuOption(user, "Manage Tasks",
        "This option lets you assign tasks to your hired "
            "henchmen and companions.\n",
        "task",
        "/lib/instances/research/domains/tasks/basicTasks.c", "persuasion");
    ret["6"] = topLevelDomainMenuOption(user, "Manage Troops",
        "Inspect your garrison and command a bounded NPC campaign with "
            "stationed troops.\n",
        "troops",
        "/lib/instances/research/domains/troops/troops/basicTroops.c",
        "persuasion");
    return ret;
}
