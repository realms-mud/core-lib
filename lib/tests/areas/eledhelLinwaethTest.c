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
        "LinwaethRegionUsesTheBoundedSettlementFootprint",
        "LinwaethRoadConnectsToExistingSouthCountry",
        "LinwaethBuildingsConnectToTheirInteriors",
        "LinwaethWerricChapterHouseHasEightConnectedRooms",
        "LinwaethKellCartYardHasSixConnectedRooms",
        "LinwaethWerricAndKellResidentsAppearAtWorksites",
        "LinwaethGrainAndKnotSupportsBothOutcomes",
        "LinwaethOutcastCampHasFiveConnectedRooms",
        "LinwaethOutcastResidentsAppearAtTheirWorksites",
        "LinwaethWinterForCampSupportsThreeOutcomes",
        "LinwaethTownSchoolHasTwoConnectedRooms",
        "LinwaethTownSchoolHasTobiasAndTeachingSources",
        "LinwaethKellYardInvestigationWaitsForRegionalEvidence",
        "LinwaethMarketRooftopsHasFourConnectedRooms",
        "LinwaethMarketRooftopsConnectsStableAndFreightShed",
        "LinwaethSouthWallCulvertHasThreeConnectedRooms",
        "LinwaethSouthWallCulvertConnectsTheWestTrackToMarket",
        "SouthCoastOneAmbushGroundHasThreeRoomsAndPreservesTheRoad",
        "SouthCoastOneAmbushGroundHasHannaMemorialAndStoneOffering",
        "SouthCoastOneKelpPitsHasThreeRoomsAndPreservesTheCoastMap",
        "SouthCoastOneKelpPitsHasItsResidentsAndWorksite",
        "SouthCoastOneSouterrainHasSixRoomsAndPreservesTheCoastMap",
        "SouthCoastOneSouterrainHasLowennaAndItsCheesemakingWorksite",
        "SouthCoastOneBehindTheCheeseRequiresPassageAndNicheDiscovery",
        "SouthCoastOneBehindTheCheeseSupportsBothNicheChoices",
        "SouthCoastOneSayHisNameRequiresJoryBeforeBrannoc",
        "SouthCoastOneSayHisNameSupportsCairnAndCalderOutcomes",
        "LinwaethLoomingStagHasNineConnectedRooms",
        "LinwaethBlackBeamResidentsAppearAtWorksites",
        "LinwaethBlackBeamQuestSupportsThreeOutcomes",
        "LinwaethResidentsAppearAtTheirWorksites",
        "SouthernCoastRoadConnectsLinwaethAndAnor",
        "SouthernCoastAndAnorResidentsAppearAtTheirWorksites",
        "SouthernBackcountryEncountersMatchTheirRegionalLevels"
    }));
}
