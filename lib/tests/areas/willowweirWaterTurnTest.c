//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Environment;
object Resident;
string QuestPath =
    "/areas/northern-road/ethyl-corridor/willowweir/quests/water-turn.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("willowweirtest");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Environment =
        clone_object("/lib/tests/support/environment/harvestRoom.c");
    move_object(Player, Environment);
    set_this_player(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Resident))
    {
        destruct(Resident);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(Environment))
    {
        destruct(Environment);
    }
}

/////////////////////////////////////////////////////////////////////////////
void NavenCanAssignTheWaterInvestigation()
{
    Resident = clone_object(
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/"
        "yard-keeper.c");
    move_object(Resident, Environment);

    object events = load_object(
        "/areas/northern-road/ethyl-corridor/willowweir/quests/"
        "resident-events.c");

    ExpectTrue(events->receiveEvent(Resident,
        "willowweirBeginWater", Player));
    ExpectEq("started", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void WaterInvestigationRequiresTheWeirBankAndPressLedger()
{
    object quest = load_object(QuestPath);
    ExpectTrue(Player->beginQuest(QuestPath));
    ExpectFalse(quest->receiveEvent(Player, "readPressLedger"));

    object weir = load_object(
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/"
        "old-weir.c");
    ExpectTrue(weir->investigate("weir setting"));
    ExpectEq("weir checked", Player->questState(QuestPath));

    object bank = load_object(
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/"
        "ditch-bank.c");
    ExpectTrue(bank->investigate("washed bank"));
    ExpectEq("bank checked", Player->questState(QuestPath));

    object cellar = load_object(
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/"
        "11x1.c");
    ExpectTrue(cellar->investigate("press ledger"));
    ExpectEq("ready", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void WaterInvestigationSupportsBothPracticalResolutions()
{
    object quest = load_object(QuestPath);
    ExpectTrue(Player->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(Player, "inspectWeirSetting"));
    ExpectTrue(quest->receiveEvent(Player, "inspectDitchBank"));
    ExpectTrue(quest->receiveEvent(Player, "readPressLedger"));
    ExpectTrue(quest->receiveEvent(Player, "repairCommonDitch"));
    ExpectTrue(Player->questIsCompleted(QuestPath));

    object otherPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    otherPlayer->Name("willowweirtest2");
    ExpectTrue(otherPlayer->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(otherPlayer, "inspectWeirSetting"));
    ExpectTrue(quest->receiveEvent(otherPlayer, "inspectDitchBank"));
    ExpectTrue(quest->receiveEvent(otherPlayer, "readPressLedger"));
    ExpectTrue(quest->receiveEvent(otherPlayer, "setWaterRotation"));
    ExpectTrue(otherPlayer->questIsCompleted(QuestPath));
    destruct(otherPlayer);
}

/////////////////////////////////////////////////////////////////////////////
void PressCellarConnectsBackToTheOrchardAndRootBedsAreHarvestable()
{
    string surfacePath =
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/"
        "press-yard.c";
    object surface = load_object(surfacePath);
    object cellar = load_object(
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/12x0.c");
    ExpectEq("/areas/northern-road/ethyl-corridor/willowweir-press-cellar/"
        "12x0.c", surface->getExitDirections()["default"]["down"]);
    ExpectEq(surfacePath, cellar->getExitDirections()["default"]["up"]);

    object wellField = load_object(
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/well-field.c");
    move_object(Player, wellField);
    string statistics = wellField->harvestStatistics(Player, "carrot");
    ExpectTrue(strstr(statistics, "Name: Carrot") >= 0);
    ExpectTrue(strstr(statistics, "season is autumn") >= 0);
}
