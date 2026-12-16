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

    ExpectTrue(recipeCount > 0);
}
