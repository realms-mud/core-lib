//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string QuestPath =
    "/areas/eledhel/southern-city/quests/a-name-at-the-gate.c";

void Init()
{
    selectTestMethods(({
        "SouthgateArrivalConnectsTheGatehouseAndStartStreet",
        "GateIntroductionChitsAreOrderedAndPaymentNeedsFunds",
        "GateIntroductionResolutionsArePlayerSpecific"
    }));
}

void Setup()
{
    Region = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Harvested = ({});
    Spawned = ({});
}

private object findResident(object room, string name)
{
    object found = 0;

    foreach (object inhabitant in all_inventory(room))
    {
        if (inhabitant != Player && inhabitant->id(name))
        {
            found = inhabitant;
        }
    }

    return found;
}

void SouthgateArrivalConnectsTheGatehouseAndStartStreet()
{
    object region = load_object(
        "/areas/eledhel/southern-city/southern-city.c");
    object outerGate = load_object("/areas/eledhel/southern-city/12x0.c");
    object gate = clone_object("/areas/eledhel/southern-city/12x1.c");
    object start = load_object("/areas/eledhel/southern-city/12x2.c");
    object jeweler = clone_object("/areas/eledhel/southern-city/13x6.c");
    object odrel = findResident(gate, "Odrel Vanne");
    object gateTelya = findResident(gate, "Telya");
    object jewelerTelya = findResident(jeweler, "Telya");

    ExpectEq(2, region->regionLevel());
    ExpectEq("/areas/eledhel/southern-city/12x1.c",
        outerGate->getExitDirections()["default"]["north"]);
    ExpectEq("south gate house", outerGate->decoratorType(0));
    ExpectEq("road intersection", start->decoratorType(0));
    ExpectEq("/areas/eledhel/southern-city/12x0.c",
        gate->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/12x2.c",
        gate->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/south-gate-wall/0x0.c",
        gate->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/eledhel/southern-city/12x1.c",
        start->getExitDirections()["default"]["south"]);
    ExpectTrue(gate->isEnvironmentalElement("gate ledger"));
    ExpectTrue(objectp(odrel));
    ExpectTrue(odrel->hasTopic("gate chits") > -1);
    ExpectTrue(odrel->hasTopic("gate rumors") > -1);
    ExpectFalse(objectp(gateTelya));
    ExpectTrue(objectp(jewelerTelya));
    ExpectTrue(jewelerTelya->hasTopic("jewelry work") > -1);
    Harvested += ({ region, outerGate, gate, start, jeweler });
    Spawned += ({ odrel, jewelerTelya });
}

void GateIntroductionChitsAreOrderedAndPaymentNeedsFunds()
{
    object gate = clone_object("/areas/eledhel/southern-city/12x1.c");
    object wainwright = clone_object(
        "/areas/eledhel/southern-city/wainwright/0x1.c");
    object berth = clone_object("/areas/eledhel/southern-city/23x4.c");
    object halls = clone_object(
        "/areas/eledhel/southern-city/halls-of-justice/1x0.c");
    object start = clone_object("/areas/eledhel/southern-city/12x2.c");
    object odrel = findResident(gate, "Odrel Vanne");
    object halwen = findResident(wainwright, "Halwen");
    object faler = findResident(berth, "Faler");
    object averin = findResident(halls, "Averin");
    object carn = findResident(start, "Carn");
    object events = load_object(
        "/areas/eledhel/southern-city/quests/resident-events.c");

    ExpectTrue(objectp(odrel));
    ExpectTrue(objectp(halwen));
    ExpectTrue(objectp(faler));
    ExpectTrue(objectp(averin));
    ExpectTrue(objectp(carn));
    set_this_player(Player);
    move_object(Player, gate);
    ExpectTrue(objectp(odrel));
    ExpectTrue(events->receiveEvent(
        odrel, "beginGateIntroduction", Player));
    ExpectEq("started", Player->questState(QuestPath));

    move_object(Player, berth);
    ExpectTrue(events->receiveEvent(faler, "deliverBerthChit", Player));
    ExpectEq("started", Player->questState(QuestPath));

    move_object(Player, wainwright);
    ExpectTrue(events->receiveEvent(halwen, "deliverWheelChit", Player));
    ExpectEq("wheel checked", Player->questState(QuestPath));
    move_object(Player, berth);
    ExpectTrue(events->receiveEvent(faler, "deliverBerthChit", Player));
    ExpectEq("berth recorded", Player->questState(QuestPath));
    move_object(Player, halls);
    ExpectTrue(events->receiveEvent(
        averin, "recordPetitionReceipt", Player));
    ExpectEq("petition stamped", Player->questState(QuestPath));

    move_object(Player, start);
    ExpectTrue(events->receiveEvent(carn, "deliverCarnReceipt", Player));
    ExpectEq("ready", Player->questState(QuestPath));
    Player->Money(5);
    ExpectTrue(events->receiveEvent(carn, "payCarnLevy", Player));
    ExpectEq("ready", Player->questState(QuestPath));
    ExpectEq(5, Player->Money());
    Player->Money(50);
    ExpectTrue(events->receiveEvent(carn, "payCarnLevy", Player));
    ExpectEq("levy paid", Player->questState(QuestPath));
    ExpectEq(60, Player->Money());
    Harvested += ({ gate, wainwright, berth, halls, start });
    Spawned += ({ odrel, halwen, faler, averin, carn });
}

void GateIntroductionResolutionsArePlayerSpecific()
{
    object quest = load_object(QuestPath);
    object gate = clone_object("/areas/eledhel/southern-city/12x1.c");
    object vouchedPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    object reportedPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    object odrel = findResident(gate, "Odrel Vanne");
    object events = load_object(
        "/areas/eledhel/southern-city/quests/resident-events.c");

    ExpectTrue(vouchedPlayer->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(vouchedPlayer, "deliverWheelChit"));
    ExpectTrue(quest->receiveEvent(vouchedPlayer, "deliverBerthChit"));
    ExpectTrue(quest->receiveEvent(
        vouchedPlayer, "recordPetitionReceipt"));
    ExpectTrue(quest->receiveEvent(vouchedPlayer, "deliverCarnReceipt"));
    ExpectTrue(quest->receiveEvent(vouchedPlayer, "vouchForCarn"));
    ExpectEq("vouched for Carn", vouchedPlayer->questState(QuestPath));
    ExpectEq(20, vouchedPlayer->Money());

    ExpectTrue(reportedPlayer->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(reportedPlayer, "deliverWheelChit"));
    ExpectTrue(quest->receiveEvent(reportedPlayer, "deliverBerthChit"));
    ExpectTrue(quest->receiveEvent(
        reportedPlayer, "recordPetitionReceipt"));
    ExpectTrue(quest->receiveEvent(reportedPlayer, "deliverCarnReceipt"));
    ExpectTrue(quest->receiveEvent(reportedPlayer, "reportCarnLevy"));
    ExpectEq("levy reported", reportedPlayer->questState(QuestPath));
    ExpectEq("vouched for Carn", vouchedPlayer->questState(QuestPath));
    ExpectEq(20, reportedPlayer->Money());
    move_object(vouchedPlayer, gate);
    ExpectTrue(events->receiveEvent(odrel, "shareGateRumor", vouchedPlayer));
    move_object(reportedPlayer, gate);
    ExpectTrue(events->receiveEvent(odrel, "shareGateRumor", reportedPlayer));
    ExpectEq("vouched for Carn", vouchedPlayer->questState(QuestPath));
    ExpectEq("levy reported", reportedPlayer->questState(QuestPath));
    destruct(vouchedPlayer);
    destruct(reportedPlayer);
    Harvested += ({ gate });
    Spawned += ({ odrel });
}
