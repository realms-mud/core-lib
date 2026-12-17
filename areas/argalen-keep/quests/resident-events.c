//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string AlanaPath =
    "/areas/argalen-keep/characters/alana/alana.c";
private string RavenQuest =
    "/areas/argalen-keep/quests/raven-is-missing.c";
private string KeepTutorial =
    "/areas/argalen-keep/quests/keep-domain-tutorial.c";
private string CraftingTutorial =
    "/areas/argalen-keep/quests/crafting-tutorial.c";
private string LordPath =
    "/areas/argalen-keep/characters/lord-argalen/lord-argalen.c";
private mapping questEvents = ([
    "findRaven":1,
    "returnRaven":1,
    "askHalgaladh":1
]);

/////////////////////////////////////////////////////////////////////////////
private void registerQuestEvents(object player)
{
    if (objectp(player) && function_exists("registerEvent", player))
    {
        player->registerEvent(this_object());
    }
}

/////////////////////////////////////////////////////////////////////////////
private int keepTutorialResearchIsComplete(object player)
{
    int ret = objectp(player) && function_exists("isResearched", player);
    string *requiredResearch = ({
        "/lib/instances/research/domains/construction/basicBuilding.c",
        "/lib/instances/research/domains/holdings/basicHoldings.c",
        "/lib/instances/research/domains/tasks/basicTasks.c",
        "/lib/instances/research/domains/troops/troops/basicTroops.c",
        "/lib/instances/research/domains/troops/combat/infantry/root.c",
        "/lib/instances/research/vehicles/craftVehicles.c",
        "/lib/instances/research/vehicles/boats/basic-boatbuilding.c",
        "/lib/instances/research/vehicles/boats/river-vessels.c",
        "/lib/instances/research/vehicles/ships/coastal-sailing-vessels.c",
        "/lib/instances/research/vehicles/vehicleCombatBasics.c",
        "/lib/instances/research/trading/basicCommerce.c",
        "/lib/instances/research/trading/market-analysis.c",
        "/lib/instances/research/trading/cargo-management.c",
        "/lib/instances/research/trading/route-planning.c"
    });

    foreach (string researchPath in requiredResearch)
    {
        ret &&= player->isResearched(researchPath);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int craftingTutorialResearchIsComplete(object player)
{
    return objectp(player) && function_exists("isResearched", player) &&
        player->isResearched(
            "/lib/instances/research/crafting/materials/craftCommonWood.c");
}

/////////////////////////////////////////////////////////////////////////////
private int craftingTutorialRecipeResearchIsComplete(object player)
{
    return objectp(player) && function_exists("isResearched", player) &&
        player->isResearched(
            "/lib/instances/research/crafting/weapons/craftWeapons.c") &&
        player->isResearched(
            "/lib/instances/research/crafting/weapons/maces/"
            "craftBasicMace.c");
}

/////////////////////////////////////////////////////////////////////////////
private int hasFourOakOnHand(object player)
{
    int quantity = 0;
    string oakPath = "/lib/instances/items/materials/wood/oak.c";

    if (objectp(player))
    {
        foreach (object item in all_inventory(player))
        {
            if (objectp(item) && program_name(item) == oakPath)
            {
                int itemQuantity = to_int(item->query("quantity"));
                quantity += itemQuantity > 0 ? itemQuantity : 1;
            }
        }
    }
    return quantity >= 4;
}

/////////////////////////////////////////////////////////////////////////////
private int craftingTutorialClubUsesOak(object item)
{
    int ret = 0;
    mapping materials = objectp(item) ?
        item->query("crafting materials") : 0;
    if (objectp(item) && item->query("blueprint") == "club" &&
        mappingp(materials) && mappingp(materials["club head"]) &&
        mappingp(materials["haft"]))
    {
        ret = materials["club head"]["wood"] == "oak" &&
            materials["haft"]["wood"] == "oak";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void advanceKeepTutorial(object player, string eventName)
{
    object quest = load_object(KeepTutorial);
    if (objectp(quest) && player->questIsActive(KeepTutorial))
    {
        quest->receiveEvent(player, eventName, 0);
        if ((eventName == "onDomainHenchmanHired" ||
            eventName == "onDomainDutyAssigned") &&
            player->questState(KeepTutorial) == "research" &&
            keepTutorialResearchIsComplete(player))
        {
            quest->receiveEvent(player, "onResearchActionCompleted", 0);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private void advanceCraftingTutorial(object player, string eventName,
    mixed subject)
{
    object quest = load_object(CraftingTutorial);
    if (objectp(quest) && player->questIsActive(CraftingTutorial))
    {
        if (eventName == "onResearchCompleted")
        {
            if (player->questState(CraftingTutorial) == "research" &&
                craftingTutorialResearchIsComplete(player))
            {
                quest->receiveEvent(player,
                    "onCraftingTutorialMaterialResearchCompleted", 0);
            }
            if (player->questState(CraftingTutorial) == "recipe research" &&
                craftingTutorialRecipeResearchIsComplete(player))
            {
                quest->receiveEvent(player,
                    "onCraftingTutorialRecipeResearchCompleted", 0);
            }
        }
        else if (eventName == "onResourceHarvested" &&
            player->questState(CraftingTutorial) == "materials" &&
            objectp(subject) &&
            program_name(subject) ==
                "/lib/instances/items/materials/wood/oak.c" &&
            hasFourOakOnHand(player))
        {
            quest->receiveEvent(player, "onOakHarvested", subject);
        }
        else if (eventName == "onCraftingCompleted" &&
            player->questState(CraftingTutorial) == "crafting" &&
            craftingTutorialClubUsesOak(subject))
        {
            quest->receiveEvent(player, "onOakClubCrafted", subject);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private void advanceTutorialFromEvent(object player, string eventName,
    mixed data)
{
    if (objectp(player) && stringp(eventName))
    {
        if (eventName == "onResearchCompleted")
        {
            if (player->questIsActive(KeepTutorial) &&
                player->questState(KeepTutorial) == "research" &&
                keepTutorialResearchIsComplete(player))
            {
                advanceKeepTutorial(player, "onResearchActionCompleted");
            }
            advanceCraftingTutorial(player, eventName, data);
        }
        else
        {
            advanceCraftingTutorial(player, eventName, data);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, mixed player)
{
    int handled = 0;
    if (objectp(resident) && function_exists("questIsActive", resident))
    {
        advanceTutorialFromEvent(resident, event, player);
        handled = 1;
    }
    else if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        if (program_name(resident) == AlanaPath &&
            event == "beginRavenMissing")
        {
            handled = 1;
            object quest = load_object(RavenQuest);
            if (player->beginQuest(RavenQuest))
            {
                player->onStateChanged(quest, player->questState(RavenQuest));
                tell_object(player, "Your quest journal now records " +
                    quest->name() + ".\n");
            }
            else
            {
                tell_object(player, "Alana's search is already in your "
                    "journal or is no longer available.\n");
            }
        }
        else if (program_name(resident) == AlanaPath &&
            member(questEvents, event) >= 0)
        {
            handled = 1;
            if (player->questIsActive(RavenQuest) &&
                load_object(RavenQuest)->receiveEvent(player, event))
            {
                player->onStateChanged(load_object(RavenQuest),
                    player->questState(RavenQuest));
            }
            else
            {
                tell_object(player, "You need Alana's raven search in "
                    "your journal before following this clue.\n");
            }
        }
        else if (program_name(resident) == LordPath &&
            (event == "beginKeepTutorial" ||
                event == "resumeKeepTutorial"))
        {
            handled = 1;
            object quest = load_object(KeepTutorial);
            int ownsKeep = function_exists(
                "getPlayerHoldingLocations", player) &&
                member(player->getPlayerHoldingLocations(),
                    "argalen keep") >= 0;

            if (event == "beginKeepTutorial" && !ownsKeep)
            {
                tell_object(player, "The Keep's lessons are available "
                    "after you have been entrusted with Argalen Keep.\n");
            }
            else if (!player->questIsInProgress(KeepTutorial))
            {
                if (event == "beginKeepTutorial" &&
                    player->beginQuest(KeepTutorial))
                {
                    registerQuestEvents(player);
                    player->onStateChanged(quest,
                        player->questState(KeepTutorial));
                    tell_object(player, "Your journal records " +
                        quest->name() + ".\n");
                }
                else
                {
                    tell_object(player, "Those lessons are not available "
                        "to restart. Check your journal for their current "
                        "status.\n");
                }
            }
            else
            {
                registerQuestEvents(player);
                tell_object(player, sprintf("%s: %s\n", quest->name(),
                    quest->getStateDescription(
                        player->questState(KeepTutorial))));
            }
        }
        else if (program_name(resident) == LordPath &&
            event == "openKeepDomainManagement")
        {
            handled = 1;
            int ownsKeep = function_exists(
                "getPlayerHoldingLocations", player) &&
                member(player->getPlayerHoldingLocations(),
                    "argalen keep") >= 0;

            if (ownsKeep)
            {
                object selector = clone_object(
                    "/lib/modules/domains/seneschalSelector.c");
                selector->setLocation("argalen keep");
                move_object(selector, player);
                selector->registerEvent(this_object());
                selector->initiateSelector(player);
            }
            else
            {
                tell_object(player, "Only the owner of Argalen Keep may "
                    "open its domain management records.\n");
            }
        }
        else if (program_name(resident) == LordPath &&
            (event == "beginCraftingTutorial" ||
                event == "resumeCraftingTutorial"))
        {
            handled = 1;
            object quest = load_object(CraftingTutorial);
            if (!player->questIsInProgress(CraftingTutorial))
            {
                if (event == "beginCraftingTutorial" &&
                    player->beginQuest(CraftingTutorial))
                {
                    registerQuestEvents(player);
                    player->onStateChanged(quest,
                        player->questState(CraftingTutorial));
                    tell_object(player, "Your journal records " +
                        quest->name() + ".\n");
                    advanceCraftingTutorial(player, "onResearchCompleted", 0);
                }
                else
                {
                    tell_object(player, "Those lessons are not available "
                        "to restart. Check your journal for their current "
                        "status.\n");
                }
            }
            else
            {
                registerQuestEvents(player);
                tell_object(player, sprintf("%s: %s\n", quest->name(),
                    quest->getStateDescription(
                        player->questState(CraftingTutorial))));
                advanceCraftingTutorial(player, "onResearchCompleted", 0);
            }
        }
    }
    return handled;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    caller->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorAborted(object caller)
{
    caller->cleanUp();
}
