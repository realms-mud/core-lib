//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#include <functionlist.h>
inherit "/lib/tests/framework/testFixture.c";

object Player;
string IronQuest = "/areas/eledhel/central-rural/quests/"
    "iron-that-coughs.c";
string MeasureQuest = "/areas/eledhel/central-rural/quests/"
    "a-thumb-short.c";

protected void selectTestMethods(string *selectedTests)
{
    ignoreList -= selectedTests;
    foreach (string test in functionlist(this_object(),
        RETURN_FUNCTION_NAME | NAME_INHERITED))
    {
        if (member(selectedTests, test) < 0)
        {
            ignoreList += ({ test });
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    selectTestMethods(({
        "IronThatCoughsTracksConfirmedEvidenceAndAChoice",
        "ShortMeasureInvestigationSeparatesErrorFromFraud",
        "WestGateKeepsHarvestNodesAndItsRoomCount",
        "DeepWildStagesAddRoomsAndKeepReciprocalBoundaries"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("farmer");
    Player.addCommands();
    Player.colorConfiguration("none");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
protected int countRegionRooms(object region)
{
    int count = 0;
    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping cell = region->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                count++;
            }
        }
    }
    return count;
}

void IronThatCoughsTracksConfirmedEvidenceAndAChoice()
{
    object quest = load_object(IronQuest);

    ExpectTrue(Player->beginQuest(IronQuest));
    ExpectEq("started", Player->questState(IronQuest));
    ExpectFalse(quest->receiveEvent(Player, "compareMillPin"));
    ExpectTrue(quest->receiveEvent(Player, "inspectBrokenShare"));
    ExpectEq("share inspected", Player->questState(IronQuest));
    ExpectTrue(quest->receiveEvent(Player, "compareMillPin"));
    ExpectTrue(quest->receiveEvent(Player, "readRoadSlate"));
    ExpectTrue(quest->receiveEvent(Player, "readTallyBoard"));
    ExpectTrue(quest->receiveEvent(Player, "findIronCache"));
    ExpectTrue(quest->receiveEvent(Player, "confirmCacheRuts"));
    ExpectEq("ready", Player->questState(IronQuest));
    ExpectTrue(quest->receiveEvent(Player, "helpJory"));
    ExpectEq("help Jory", Player->questState(IronQuest));
    ExpectTrue(quest->questSucceeded(Player));
}

/////////////////////////////////////////////////////////////////////////////
void ShortMeasureInvestigationSeparatesErrorFromFraud()
{
    object quest = load_object(MeasureQuest);

    ExpectTrue(Player->beginQuest(MeasureQuest));
    ExpectTrue(quest->receiveEvent(Player, "compareLedgers"));
    ExpectTrue(quest->receiveEvent(Player, "testCommonMeasure"));
    ExpectTrue(quest->receiveEvent(Player, "traceRimBand"));
    ExpectEq("ready", Player->questState(MeasureQuest));
    ExpectTrue(quest->receiveEvent(Player, "settleMeasureQuietly"));
    ExpectEq("quiet repair", Player->questState(MeasureQuest));
}

/////////////////////////////////////////////////////////////////////////////
void WestGateKeepsHarvestNodesAndItsRoomCount()
{
    object region = load_object("/areas/eledhel/central-rural/region.c");
    object berries = load_object("/areas/eledhel/central-rural/21x6.c");
    object grain = load_object("/areas/eledhel/central-rural/21x3.c");
    int placedRooms = 0;

    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping cell = region->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                placedRooms++;
            }
        }
    }
    ExpectEq(25, placedRooms);
    ExpectSubStringMatch("blackberry",
        lower_case(berries->harvestStatistics(Player)));
    ExpectSubStringMatch("barley",
        lower_case(grain->harvestStatistics(Player)));
    ExpectTrue(function_exists("investigate",
        load_object("/areas/eledhel/central-rural/cellar/1x1.c")));
}

/////////////////////////////////////////////////////////////////////////////
void DeepWildStagesAddRoomsAndKeepReciprocalBoundaries()
{
    object westWilds = load_object(
        "/areas/eledhel/west-rural-two/region.c");
    object evenholt = load_object("/areas/evenholt/grounds/region.c");
    object first = load_object(
        "/areas/eledhel/west-rural-two/deep-wilds-one/region.c");
    object second = load_object(
        "/areas/eledhel/west-rural-two/deep-wilds-two/region.c");
    object westExit = load_object(
        "/areas/eledhel/west-rural-two/24x4.c");
    object firstEntry = load_object(
        "/areas/eledhel/west-rural-two/deep-wilds-one/0x1.c");
    object firstExit = load_object(
        "/areas/eledhel/west-rural-two/deep-wilds-one/4x1.c");
    object secondEntry = load_object(
        "/areas/eledhel/west-rural-two/deep-wilds-two/0x1.c");
    object secondExit = load_object(
        "/areas/eledhel/west-rural-two/deep-wilds-two/4x1.c");
    object evenholtEntry = load_object("/areas/evenholt/grounds/0x4.c");

    ExpectEq(132, countRegionRooms(westWilds));
    ExpectEq(51, countRegionRooms(evenholt));
    ExpectEq(7, countRegionRooms(first));
    ExpectEq(7, countRegionRooms(second));
    ExpectEq("/areas/eledhel/west-rural-two/deep-wilds-one/0x1.c",
        westExit->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/west-rural-two/24x4.c",
        firstEntry->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/west-rural-two/deep-wilds-two/0x1.c",
        firstExit->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/west-rural-two/deep-wilds-one/4x1.c",
        secondEntry->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/evenholt/grounds/0x4.c",
        secondExit->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/west-rural-two/deep-wilds-two/4x1.c",
        evenholtEntry->getExitDirections()["default"]["west"]);
}
