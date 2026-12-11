//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("From Tree to Tool");
    setDescription("A standalone introduction to researching, harvesting, "
        "and crafting with wood. Normal research, harvesting, recipe, skill, "
        "and material requirements still apply.");

    addState("research", "Learn Craft Common Wood through the normal "
        "research flow. This knowledge covers common woods such as pine "
        "and oak.");
    addState("materials", "Harvest at least three units of oak and carry "
        "them. The harvest command's normal equipment, skill, and "
        "environment requirements apply.");
    addState("crafting", "Use the normal crafting menus to complete a "
        "recipe that uses oak. The recipe's research, skill, and material "
        "requirements still apply.");
    addState("completed", "You have learned the common wood knowledge, "
        "harvested oak, and completed a recipe using that material.", 0,
        "success");

    addTransition("research", "materials",
        "onCraftingTutorialResearchCompleted");
    addTransition("materials", "crafting", "onOakHarvested");
    addTransition("crafting", "completed", "onOakCrafted");

    setInitialState("research");
}
