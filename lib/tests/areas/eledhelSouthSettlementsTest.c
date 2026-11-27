//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

void RunSelectedTests()
{
    runSelectedTests(({
        "RhaedhenResidentsAppearAtTheirWorksites",
        "TirwenBranchesFromTheMeasuredKingsRoad",
        "TirwenResidentsAppearAtTheirWorksites",
        "DhorlenBranchesFromTheMeasuredRoadAndCrossesTheRiver",
        "DhorlenMillerAppearsAtTheWaterMill",
        "HadrathWatchlandsContainTwoHundredConnectedRooms",
        "HadrathExplorationSitesConnectBackToTheirApproaches",
        "HadrathFalseTallyCanReachBothResolutions",
        "HadrathResidentsAppearAtTheirWorksites"
    }));
}
