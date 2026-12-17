//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Argalen's Crafting Lessons");
    setDescription("Lord Argalen's optional woodworking lessons teach "
        "ordinary material research, a real recipe, gathering its required "
        "materials, and completing the item through the crafting system.");

    addState("research", "Learn Craft Common Wood through normal research. "
        "The lesson provides no research or materials.");
    addState("recipe research", "Learn Craft Weapons, then Craft Basic Mace. "
        "The recipe requires its ordinary weapon-smithing prerequisite; "
        "unrelated research does not count.");
    addState("materials", "Gather four oak through ordinary harvesting. "
        "The club recipe needs two oak for its head and two for its haft. "
        "Oak requires Craft Common Wood and wood crafting skill 3 to meet "
        "its material-quality prerequisite.");
    addState("crafting", "Use the normal crafting menu to make a club with "
        "oak for both components. The recipe, material quantities, and "
        "crafting skill prerequisites remain in force.");
    addState("completed", "You have researched a real recipe, gathered "
        "four oak meeting its skill-3 quality requirement, and crafted an "
        "oak club through the "
        "ordinary research, harvesting, and crafting systems.", 0,
        "success");

    addTransition("research", "recipe research",
        "onCraftingTutorialMaterialResearchCompleted");
    addTransition("recipe research", "materials",
        "onCraftingTutorialRecipeResearchCompleted");
    addTransition("materials", "crafting", "onOakHarvested");
    addTransition("crafting", "completed", "onOakClubCrafted");

    setInitialState("research");
}
