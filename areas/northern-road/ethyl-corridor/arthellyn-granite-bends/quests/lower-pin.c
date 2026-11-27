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
private void giveRewards(object player, string result)
{
    object primer = clone_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "items/flag-primer.c");
    object token = clone_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "items/gray-wolf-token.c");

    player->addExperience(125);
    move_object(primer, player);
    move_object(token, player);
    tell_object(player, result + " Mairen gives you her flag primer and "
        "a Gray Wolf token. You gain 125 experience.\n");
}

/////////////////////////////////////////////////////////////////////////////
public void rewardReportedWenlo(object player)
{
    giveRewards(player, "Wenlo accepts the contract's consequence.");
}

/////////////////////////////////////////////////////////////////////////////
public void rewardWenloConfessed(object player)
{
    giveRewards(player, "Wenlo pays for the repair and makes his own "
        "confession.");
}

/////////////////////////////////////////////////////////////////////////////
public void rewardSecretKept(object player)
{
    giveRewards(player, "The lower staff is repaired without a public "
        "account of the damage.");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Lower Pin");
    setDescription("Mairen asks me to learn why the lower signal pin "
        "split and see that the staff is properly repaired.");
    addState("started", "Mairen asked me to trace the split lower pin.");
    addState("pin found", "The split pin carries quarry paint scraped "
        "from the staff.");
    addState("paint matched", "The paint matches the quarry cart that "
        "struck the signal staff.");
    addState("Ilsa heard", "Ilsa confirms that her father's quarry cart "
        "hit the staff and that he concealed it.");
    addState("Wenlo confronted", "Wenlo has heard the evidence and can "
        "answer for the damaged signal staff.");
    addState("pin forged", "Ferrin has forged a replacement pin from "
        "iron brought down from the north pass.");
    addState("wenlo reported", "Mairen has reported Wenlo's concealment; "
        "the quarry loses a season of its contract.");
    addState("wenlo confessed", "Wenlo has confessed and paid for a new "
        "iron pin; Mairen accepts his account.");
    addState("secret kept", "The staff has a new pin, but Ilsa will not "
        "speak to me again.");
    addTransition("started", "pin found", "findSplitPinHalf");
    addTransition("pin found", "paint matched", "matchQuarryPaint");
    addTransition("paint matched", "Ilsa heard", "recordIlsaTestimony");
    addTransition("Ilsa heard", "Wenlo confronted", "confrontWenlo");
    addTransition("Wenlo confronted", "pin forged", "forgeLowerPin");
    addTransition("pin forged", "wenlo reported", "reportWenlo");
    addTransition("pin forged", "wenlo confessed",
        "persuadeConfession");
    addTransition("pin forged", "secret kept", "keepSecret");
    addFinalState("wenlo reported", "success");
    addFinalState("wenlo confessed", "success");
    addFinalState("secret kept", "success");
    addEntryAction("wenlo reported", "rewardReportedWenlo");
    addEntryAction("wenlo confessed", "rewardWenloConfessed");
    addEntryAction("secret kept", "rewardSecretKept");
    setInitialState("started");
}
