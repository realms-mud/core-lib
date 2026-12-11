//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

private void giveCheese(object player)
{
    object cheese = clone_object(
        "/areas/eledhel/south-coast-one/souterrain/items/"
        "lowennas-cheese.c");

    move_object(cheese, player);
}

/////////////////////////////////////////////////////////////////////////////
public void rewardSealedNiche(object player)
{
    giveCheese(player);
    tell_object(player, "Lowenna gives you a round of her ewe's-milk "
        "cheese for leaving the niche undisturbed.\n");
}

/////////////////////////////////////////////////////////////////////////////
public void rewardOpenedNiche(object player)
{
    object stick = clone_object(
        "/areas/eledhel/south-coast-one/souterrain/items/tide-stick.c");

    giveCheese(player);
    move_object(stick, player);
    tell_object(player, "Lowenna gives you a round of her ewe's-milk "
        "cheese. You take the old tide stick from the niche; its marks "
        "may be useful to Anor's chapel.\n");
}

protected void advanceState(object player, string state)
{
    questItem::advanceState(player, state);
    player->onStateChanged(this_object(), state);
}

protected void Setup()
{
    setName("Behind the Cheese");
    setDescription("Explore the old passage behind Lowenna's cheese "
        "shelves and decide whether to open its sealed niche.");
    addState("started", "Lowenna told you about a second passage behind "
        "the cheese shelves.");
    addState("second passage found", "You followed the narrow gap into "
        "the older passage.");
    addState("niche examined", "You examined the sealed niche beside the "
        "old hearth.");
    addState("niche left sealed", "You left the old shore tools and tide "
        "stick sealed in the niche.");
    addState("niche opened", "You opened the niche and found old shore "
        "tools and a tide stick valuable to Anor's chapel.");
    addTransition("started", "second passage found",
        "recordSecondPassage");
    addTransition("second passage found", "niche examined",
        "examineNiche");
    addTransition("niche examined", "niche left sealed",
        "leaveNicheSealed");
    addTransition("niche examined", "niche opened", "openNiche");
    addFinalState("niche left sealed", "success");
    addFinalState("niche opened", "success");
    addEntryAction("niche left sealed", "rewardSealedNiche");
    addEntryAction("niche opened", "rewardOpenedNiche");
    setInitialState("started");
}
