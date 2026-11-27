//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/minlach/quests/local-quest.c";

private string QuestPath =
    "/areas/eledhel/southern-city/quests/a-name-at-the-gate.c";

/////////////////////////////////////////////////////////////////////////////
public void rewardLocalWork(object player)
{
    string ending = player->questState(QuestPath);

    player->addExperience(100);
    player->addMoney(20);
    tell_object(player, "Odrel gives you twenty coins and a hand-drawn "
        "district note: the high street runs north to the Old City, the "
        "Halls stand in the southeast, and the quays line the eastern "
        "edge. He records your decision about Carn's levy.\n");

    if (ending == "vouched for Carn")
    {
        tell_object(player, "Odrel marks you as known at the gate.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("A Name at the Gate");
    setDescription("Odrel Vanne asks a new arrival to carry service "
        "chits around Southgate before settling Carn's unpaid levy.");
    addState("started", "Odrel gave me service chits to carry to "
        "Halwen, Faler, and Averin.");
    addState("wheel checked", "Halwen checked the wheel-mark chit and "
        "explained how a wainwright reads a wheel.");
    addState("berth recorded", "Faler recorded the berth chit and "
        "explained how the harbor assigns space.");
    addState("petition stamped", "Averin entered the petition receipt "
        "and stamped a copy for Carn.");
    addState("ready", "Carn has the stamped receipt. I can pay his levy, "
        "vouch for him, or report the unpaid amount.");
    addTransition("started", "wheel checked", "deliverWheelChit");
    addTransition("wheel checked", "berth recorded", "deliverBerthChit");
    addTransition("berth recorded", "petition stamped",
        "recordPetitionReceipt");
    addTransition("petition stamped", "ready", "deliverCarnReceipt");
    addResolution("levy paid", "I paid Carn's levy. He can keep his "
        "cart on the road, though the cost is mine.",
        "payCarnLevy");
    addResolution("vouched for Carn", "I vouched for Carn. Odrel marked "
        "the favor in his ledger and will remember my name.",
        "vouchForCarn");
    addResolution("levy reported", "I reported Carn's unpaid levy. "
        "Odrel will send the proper notice rather than conceal the debt.",
        "reportCarnLevy");
    setInitialState("started");
}
