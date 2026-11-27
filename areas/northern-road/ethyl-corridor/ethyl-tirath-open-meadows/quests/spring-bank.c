//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void advanceState(object player, string state)
{
    questItem::advanceState(player, state);
    player->onStateChanged(this_object(), state);
}

/////////////////////////////////////////////////////////////////////////////
public void rewardSpringCare(object player)
{
    player->addExperience(75);
    tell_object(player, "You gain 75 experience for caring for the "
        "spring bank.\n");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Spring's Shared Edge");
    setDescription("Erien asked me to trace the silt clouding the "
        "spring runlet before the animals are moved.");
    addState("started", "Erien asked me to inspect the spring and its "
        "lower bank.");
    addState("source checked", "The spring runs clear at its stone lip.");
    addState("bank checked", "The animals churn silt into the runlet "
        "at the lower trough.");
    addState("ready", "The source is sound; the animals' watering place "
        "is wearing away the bank.");
    addState("trough moved", "Erien arranged to move the shared trough "
        "onto firm ground.");
    addState("grazing rotated", "Erien set a grazing rotation to let "
        "the spring bank recover.");
    addTransition("started", "source checked", "inspectSpringSource");
    addTransition("source checked", "bank checked", "inspectLowerBank");
    addTransition("bank checked", "ready", "reportSpringBank");
    addTransition("ready", "trough moved", "moveSpringTrough");
    addTransition("ready", "grazing rotated", "rotateSpringGrazing");
    addFinalState("trough moved", "success");
    addFinalState("grazing rotated", "success");
    addEntryAction("trough moved", "rewardSpringCare");
    addEntryAction("grazing rotated", "rewardSpringCare");
    setInitialState("started");
}
