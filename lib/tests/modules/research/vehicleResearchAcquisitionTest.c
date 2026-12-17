//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("vehicle-research-test");
    Player->addSkillPoints(20);
    Player->addResearchPoints(2);
    Player->advanceSkill("carpentry", 2);
    Player->advanceSkill("nautical skills", 1);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Player);
}

/////////////////////////////////////////////////////////////////////////////
private void expectCatalogResearchIsReachable(mapping definition,
    string catalogName, mapping reachableItems)
{
    if (mappingp(definition) &&
        mappingp(definition["prerequisites"]))
    {
        mapping prerequisites = definition["prerequisites"];
        foreach (string prerequisite in m_indices(prerequisites))
        {
            mapping requirement = prerequisites[prerequisite];
            if (mappingp(requirement) &&
                requirement["type"] == "research")
            {
                ExpectTrue(member(reachableItems, prerequisite),
                    sprintf("%s prerequisite is not in a vehicle tree: %s",
                        catalogName, prerequisite));
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private int hasCycleFrom(object tree, string researchPath, mapping state)
{
    int ret = 0;

    if (state[researchPath] == 1)
    {
        ret = 1;
    }
    else if (state[researchPath] != 2)
    {
        state[researchPath] = 1;
        foreach (string parent in tree->getParents(researchPath))
        {
            ret |= hasCycleFrom(tree, parent, state);
        }
        state[researchPath] = 2;
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int treeHasCycle(object tree)
{
    int ret = 0;
    mapping state = ([]);

    foreach (string researchPath in tree->getResearchPaths())
    {
        if (!ret)
        {
            ret = hasCycleFrom(tree, researchPath, state);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int reachesRoot(object tree, string researchPath, string root,
    mapping visited)
{
    int ret = 0;

    if (researchPath == root)
    {
        ret = 1;
    }
    else if (!visited[researchPath])
    {
        visited[researchPath] = 1;
        foreach (string parent in tree->getParents(researchPath))
        {
            ret |= reachesRoot(tree, parent, root, visited);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int hasParentAncestor(object tree, string researchPath,
    string prerequisite, mapping visited)
{
    int ret = 0;

    if (!visited[researchPath])
    {
        visited[researchPath] = 1;
        foreach (string parent in tree->getParents(researchPath))
        {
            if (parent == prerequisite)
            {
                ret = 1;
            }
            else
            {
                ret |= hasParentAncestor(tree, parent, prerequisite,
                    visited);
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void LearnsBasicHullConstructionThroughAvailableResearchTrees()
{
    string constructionTree =
        "/lib/instances/research/vehicles/vehicleConstruction.c";
    string componentTree =
        "/lib/instances/research/vehicles/vehicleComponents.c";
    string hullConstruction =
        "/lib/instances/research/vehicles/components/"
        "basic-hull-construction.c";

    ExpectFalse(member(Player->availableResearchTrees(),
        constructionTree) > -1);
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/crafting/materials/craftCommonWood.c"));
    ExpectTrue(member(Player->availableResearchTrees(),
        constructionTree) > -1);
    ExpectTrue(Player->addResearchTree(constructionTree));
    ExpectTrue(Player->isResearched(
        "/lib/instances/research/vehicles/craftVehicles.c"));

    ExpectTrue(member(Player->availableResearchTrees(),
        componentTree) > -1);
    ExpectTrue(Player->addResearchTree(componentTree));
    ExpectTrue(Player->isResearched(
        "/lib/instances/research/vehicles/craftComponents.c"));
    ExpectTrue(Player->canResearch(hullConstruction));
    ExpectTrue(Player->initiateResearch(hullConstruction));
    ExpectTrue(Player->isResearched(hullConstruction));
}

/////////////////////////////////////////////////////////////////////////////
void LearnsVehicleCombatBasicsThroughAvailableResearchTrees()
{
    string constructionTree =
        "/lib/instances/research/vehicles/vehicleConstruction.c";
    string combatTree = "/lib/instances/research/vehicles/vehicleCombat.c";
    string combatRoot =
        "/lib/instances/research/vehicles/vehicleCombatBasics.c";

    ExpectFalse(member(Player->availableResearchTrees(), combatTree) > -1);
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/crafting/materials/craftCommonWood.c"));
    ExpectTrue(Player->addResearchTree(constructionTree));
    ExpectTrue(Player->isResearched(
        "/lib/instances/research/vehicles/craftVehicles.c"));

    Player->advanceSkill("weapon smithing", 3);
    Player->advanceSkill("tactics", 2);
    ExpectTrue(member(Player->availableResearchTrees(), combatTree) > -1);
    ExpectTrue(Player->addResearchTree(combatTree));
    ExpectTrue(Player->isResearched(combatRoot));
}

/////////////////////////////////////////////////////////////////////////////
void LearnsDomainResearchThroughAvailableResearchTree()
{
    string tree = "/lib/instances/research/domains/domainStewardship.c";
    string administration =
        "/lib/instances/research/domains/administration/"
        "basicAdministration.c";
    string holdings =
        "/lib/instances/research/domains/holdings/basicHoldings.c";
    string tasks = "/lib/instances/research/domains/tasks/basicTasks.c";
    string building =
        "/lib/instances/research/domains/construction/basicBuilding.c";
    string keep =
        "/lib/instances/research/domains/construction/keeps/buildKeep.c";
    string troops =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    string infantry =
        "/lib/instances/research/domains/troops/combat/infantry/root.c";

    ExpectTrue(member(Player->availableResearchTrees(), tree) > -1);
    ExpectTrue(Player->addResearchTree(tree));
    ExpectTrue(Player->isResearched(
        "/lib/instances/research/domains/hiring/basicHiring.c"));
    ExpectTrue(Player->initiateResearch(administration));
    ExpectTrue(Player->initiateResearch(holdings));
    ExpectTrue(Player->initiateResearch(tasks));
    ExpectTrue(Player->canResearch(building));
    ExpectFalse(Player->canResearch(keep));
    ExpectTrue(Player->initiateResearch(building));
    ExpectTrue(Player->canResearch(keep));
    ExpectTrue(Player->initiateResearch(keep));
    ExpectTrue(Player->initiateResearch(troops));
    ExpectTrue(Player->canResearch(infantry));
    ExpectTrue(Player->initiateResearch(infantry));

    object infantryTree = getService("research")->researchTree(
        "/lib/instances/research/domains/troops/combat/infantry.c");
    ExpectEq("domains", infantryTree->Source());
}

/////////////////////////////////////////////////////////////////////////////
void VehicleCatalogResearchPrerequisitesBelongToResearchTrees()
{
    object vehicleService = getService("vehicle");
    object researchService = getService("research");
    object skillsService = getService("skills");
    string *treePaths = ({
        "/lib/instances/research/vehicles/vehicleConstruction.c",
        "/lib/instances/research/vehicles/vehicleComponents.c",
        "/lib/instances/research/vehicles/vehicleCombat.c"
    });
    mapping reachableItems = ([]);

    foreach (string treePath in treePaths)
    {
        object tree = researchService->researchTree(treePath);
        ExpectTrue(objectp(tree), sprintf("Missing research tree: %s",
            treePath));
        if (objectp(tree))
        {
            foreach (string researchPath in tree->getResearchPaths())
            {
                reachableItems[researchPath] = treePath;
            }
        }

    }

    foreach (string researchPath in m_indices(reachableItems))
    {
        mapping prerequisites =
            researchService->getResearchPrerequisites(researchPath);
        foreach (string prerequisite in m_indices(prerequisites))
        {
            mapping requirement = prerequisites[prerequisite];
            if (mappingp(requirement) &&
                requirement["type"] == "skill")
            {
                ExpectTrue(skillsService->isValidSkill(prerequisite),
                    sprintf("%s uses unknown skill prerequisite %s",
                        researchPath, prerequisite));
            }
        }
    }

    foreach (string vehicleType in vehicleService->queryAllVehicleTypes())
    {
        mapping blueprint =
            vehicleService->queryVehicleBlueprint(vehicleType);
        expectCatalogResearchIsReachable(blueprint,
            sprintf("Vehicle %s", vehicleType), reachableItems);
    }

    foreach (string component in vehicleService->queryAllComponents())
    {
        mapping definition = vehicleService->queryComponent(component);
        expectCatalogResearchIsReachable(definition,
            sprintf("Component %s", component), reachableItems);
    }
}

/////////////////////////////////////////////////////////////////////////////
void VehicleResearchTreesHaveConsistentAcyclicGraphs()
{
    object researchService = getService("research");
    string *treePaths = ({
        "/lib/instances/research/vehicles/vehicleConstruction.c",
        "/lib/instances/research/vehicles/vehicleComponents.c",
        "/lib/instances/research/vehicles/vehicleCombat.c"
    });
    mapping trees = ([]);
    mapping treeMembership = ([]);

    foreach (string treePath in treePaths)
    {
        object tree = researchService->researchTree(treePath);
        ExpectTrue(objectp(tree), sprintf("Missing research tree: %s",
            treePath));
        if (objectp(tree))
        {
            trees[treePath] = tree;
            string root = tree->TreeRoot();
            string *researchPaths = tree->getResearchPaths();

            ExpectTrue(member(researchPaths, root) >= 0,
                sprintf("%s root is not a registered research path",
                    treePath));
            ExpectFalse(treeHasCycle(tree),
                sprintf("%s contains a research tree cycle", treePath));

            foreach (string researchPath in researchPaths)
            {
                if (!treeMembership[researchPath])
                {
                    treeMembership[researchPath] = ({});
                }
                treeMembership[researchPath] += ({ treePath });

                ExpectTrue(objectp(
                    researchService->researchObject(researchPath)),
                    sprintf("%s is not a real research item", researchPath));
                ExpectTrue(reachesRoot(tree, researchPath, root, ([])),
                    sprintf("%s is unreachable from the root of %s",
                        researchPath, treePath));
            }
        }
    }

    foreach (string treePath in m_indices(trees))
    {
        object tree = trees[treePath];
        foreach (string researchPath in tree->getResearchPaths())
        {
            mapping prerequisites =
                researchService->getResearchPrerequisites(researchPath);
            if (mappingp(prerequisites))
            {
                foreach (string prerequisite in m_indices(prerequisites))
                {
                    mapping requirement = prerequisites[prerequisite];
                    if (mappingp(requirement) &&
                        requirement["type"] == "research" &&
                        strstr(prerequisite,
                            "/lib/instances/research/vehicles/") == 0)
                    {
                        ExpectTrue(member(treeMembership, prerequisite),
                            sprintf("%s vehicle research prerequisite is "
                                "not in a vehicle tree: %s", researchPath,
                                prerequisite));
                        if (member(treeMembership, prerequisite))
                        {
                            foreach (string prerequisiteTree in
                                treeMembership[prerequisite])
                            {
                                if (prerequisiteTree == treePath)
                                {
                                    ExpectTrue(hasParentAncestor(tree,
                                        researchPath, prerequisite, ([])),
                                        sprintf("%s requires %s but the "
                                            "prerequisite is not an ancestor "
                                            "in %s", researchPath,
                                            prerequisite, treePath));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void AdvancedVehicleResearchUsesRegisteredLeatherworkingSkill()
{
    object researchService = getService("research");
    object skillsService = getService("skills");
    string *researchPaths = ({
        "/lib/instances/research/vehicles/wagons/stagecoaches.c",
        "/lib/instances/research/vehicles/ships/longships.c"
    });

    foreach (string researchPath in researchPaths)
    {
        mapping prerequisites =
            researchService->getResearchPrerequisites(researchPath);
        ExpectTrue(mappingp(prerequisites["leatherworking"]),
            sprintf("%s should require the registered leatherworking skill",
                researchPath));
        ExpectTrue(skillsService->isValidSkill("leatherworking"),
            "Leatherworking is a valid skill identifier");
        ExpectFalse(member(prerequisites, "leather crafting"),
            sprintf("%s must not use a nonexistent skill identifier",
                researchPath));
    }
}

/////////////////////////////////////////////////////////////////////////////
void EveryEnabledHullFabricationRecipeHasRequirements()
{
    object vehicleService = getService("vehicle");
    int recipeCount = 0;

    foreach (string vehicleType in vehicleService->queryAllVehicleTypes())
    {
        mapping blueprint =
            vehicleService->queryVehicleBlueprint(vehicleType);

        if (mappingp(blueprint) &&
            mappingp(blueprint["hull construction"]))
        {
            mapping recipe = blueprint["hull construction"];
            mapping workers = recipe["workers"];
            mapping materials = blueprint["crafting materials"];
            string yardType = recipe["yard type"];
            string routeType = blueprint["route type"];

            recipeCount++;
            ExpectTrue(member(({ "wainwright", "shipyard" }),
                yardType) >= 0);
            ExpectTrue(intp(recipe["duration"]) &&
                recipe["duration"] > 0);
            ExpectTrue(mappingp(workers) && sizeof(workers));
            ExpectTrue(mappingp(materials) && sizeof(materials));

            if (yardType == "wainwright")
            {
                ExpectEq("overland", routeType);
            }
            else if (yardType == "shipyard")
            {
                ExpectTrue(member(({ "river", "maritime" }),
                    routeType) >= 0);
            }

            foreach (string role, int count in workers)
            {
                ExpectTrue(count > 0,
                    sprintf("%s has a non-positive %s requirement",
                        vehicleType, role));
            }
            foreach (string material, int count in materials)
            {
                ExpectTrue(count > 0,
                    sprintf("%s has a non-positive %s recipe quantity",
                        vehicleType, material));
            }
        }
    }

    ExpectEq(38, recipeCount);
    string *historicalSeaHulls = ({
        "balinger", "birlinn", "carrack", "catamaran", "cog",
        "crayer", "dreadnought", "galley", "galleon", "hoy",
        "hulk", "knarr", "large frigate", "longship", "man-of-war",
        "picard", "small frigate", "trireme"
    });
    foreach (string vehicleType in historicalSeaHulls)
    {
        mapping blueprint =
            vehicleService->queryVehicleBlueprint(vehicleType);
        ExpectTrue(mappingp(blueprint["hull construction"]),
            sprintf("%s should have an authored hull recipe",
                vehicleType));
        ExpectFalse(member(blueprint,
            "hull construction unavailable reason"));
    }

    string *fantasyHulls = ({
        "arcane skiff", "arcane glider", "arcane dreadnought",
        "crystal skimmer", "flying barge", "mystical man-of-war"
    });
    ExpectTrue(getService("domain")->getDomainHenchmanHireCost(
        "arcane craftsman", "apprentice") > 0);
    ExpectTrue(getService("warehouse")->isRegisteredWarehouseCommodity(
        Player, "/lib/instances/items/materials/crystal/crystal.c"));
    foreach (string vehicleType in fantasyHulls)
    {
        mapping blueprint =
            vehicleService->queryVehicleBlueprint(vehicleType);
        mapping construction = blueprint["hull construction"];
        ExpectTrue(mappingp(construction));
        ExpectTrue(member(m_indices(construction["workers"]),
            "arcane craftsman") >= 0,
            sprintf("%s should require an arcane craftsman", vehicleType));
        ExpectFalse(member(blueprint,
            "hull construction unavailable reason"));
    }
}

/////////////////////////////////////////////////////////////////////////////
void EveryVehicleBlueprintHasAnExplicitFabricationDecision()
{
    object vehicleService = getService("vehicle");

    foreach (string vehicleType in vehicleService->queryAllVehicleTypes())
    {
        mapping blueprint =
            vehicleService->queryVehicleBlueprint(vehicleType);
        int hasRecipe = mappingp(blueprint) &&
            mappingp(blueprint["hull construction"]);
        string unavailableReason = mappingp(blueprint) &&
            stringp(blueprint["hull construction unavailable reason"]) ?
            blueprint["hull construction unavailable reason"] : "";
        int hasUnavailableReason = sizeof(unavailableReason) > 0;

        ExpectTrue(hasRecipe != hasUnavailableReason,
            sprintf("%s must have a hull recipe or an explicit "
                "unavailability reason", vehicleType));
        if (hasUnavailableReason)
        {
            mapping quote = getService("vehicleHull")->
                getHullConstructionQuote(0, vehicleType, 0, "", ([]), ([]));
            ExpectTrue(member(quote["blockers"], unavailableReason) >= 0,
                sprintf("%s must expose its hull unavailability reason",
                    vehicleType));
        }
    }
}
