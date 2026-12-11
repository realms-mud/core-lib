//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

protected void advanceState(object player, string state)
{
    questItem::advanceState(player, state);
    player->onStateChanged(this_object(), state);
}

/////////////////////////////////////////////////////////////////////////////
public void rewardCampWork(object player)
{
    player->addExperience(50);
    tell_object(player, "You gain 50 experience for helping Linwaeth's "
        "outcast families.\n");
}

protected void addCampResolution(string state, string description,
    string event)
{
    addState(state, description);
    addTransition("ready", state, event);
    addFinalState(state, "success");
    addEntryAction(state, "rewardCampWork");
}

protected void Setup()
{
    setName("Winter for the Camp");
    setDescription("Learn what the outcast camp needs before deciding "
        "where its families can shelter through winter.");
    addState("started", "Lorcan asked you to count the camp and inspect "
        "the old shed.");
    addState("camp counted", "Juno has counted the households and "
        "winter stores.");
    addState("shed checked", "The old shed has room, but Kell's crates "
        "must be moved first.");
    addState("ready", "Brannoc has heard the count and will answer for "
        "the camp.");
    addTransition("started", "camp counted", "countCamp");
    addTransition("camp counted", "shed checked", "inspectWinterShed");
    addTransition("shed checked", "ready", "presentCount");
    addCampResolution("camp winters in shed",
        "The camp will shelter in the old shed and take gate work in "
        "return.", "winterInShed");
    addCampResolution("camp moves to coast road",
        "The families will move toward the coast road rather than "
        "remain by the western fields.", "moveToCoastRoad");
    addCampResolution("Kell's crates exposed",
        "The cart-yard crates are exposed, and the old shed is freed "
        "for the camp.", "exposeKellCrates");
    setInitialState("started");
}
