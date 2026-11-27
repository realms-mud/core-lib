//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

/////////////////////////////////////////////////////////////////////////////
void NorthernCorridorConnectsMinlachArthellynAndEthylTirath()
{
    string corridor = "/areas/northern-road/ethyl-corridor";
    string *stageNames = ({
        "minlach-salt-meadows", "minlach-tidal-marsh",
        "minlach-coastal-forest", "minlach-northern-coast",
        "minlach-arthellyn-coves", "arthellyn-southern-headlands",
        "arthellyn-coastal-road", "arthellyn-snowmelt-foothills",
        "arthellyn-approaches", "arthellyn-granite-bends",
        "arthellyn-sentinel-pass", "aelthir-crossroads",
        "arthellyn-north-pass", "arthellyn-false-passes",
        "ethyl-tirath-snowline", "ethyl-tirath-fir-shelves",
        "ethyl-tirath-open-meadows", "ethyl-tirath-northern-vale",
        "willowstone-north-farmlands", "willowweir-south-creek-road",
        "willowweir-south-farms", "willowweir", "ashgate-ford"
    });
    for (int stageIndex = 0; stageIndex < sizeof(stageNames); stageIndex++)
    {
        int stageNumber = stageIndex + 1;
        string stagePath = sprintf("%s/%s", corridor,
            stageNames[stageIndex]);
        object region = load_object(stagePath + "/region.c");
        object south = region->getEnvironment("12x9");
        object north = region->getEnvironment("12x0");

        ExpectEq(25, region->xDimension(), stagePath);
        ExpectEq(10, region->yDimension(), stagePath);
        ExpectTrue(objectp(south), stagePath + " south boundary");
        ExpectTrue(objectp(north), stagePath + " north boundary");

        string expectedSouth;
        if (stageNumber == 1)
        {
            expectedSouth = "/areas/minlach/1x5.c";
        }
        else if (stageNumber == 10)
        {
            expectedSouth = "/areas/arthellyn/grounds/24x4.c";
        }
        else
        {
            expectedSouth = sprintf("%s/%s/12x0.c", corridor,
                stageNames[stageIndex - 1]);
        }
        ExpectEq(expectedSouth,
            south->getExitDirections()["default"]["south"], stagePath);

        string expectedNorth;
        if (stageNumber == 9)
        {
            expectedNorth = "/areas/arthellyn/grounds/0x4.c";
        }
        else if (stageNumber < 23)
        {
            expectedNorth = sprintf("%s/%s/12x9.c", corridor,
                stageNames[stageIndex + 1]);
        }
        else
        {
            expectedNorth = north->getExitDirections()["default"]["north"];
            ExpectTrue(stringp(expectedNorth) &&
                strstr(expectedNorth, "/areas/ethyl-tirath/") == 0,
                stagePath + " Ethyl Tirath approach");
        }
        ExpectEq(expectedNorth,
            north->getExitDirections()["default"]["north"], stagePath);

        object southNeighbor = load_object(expectedSouth);
        object northNeighbor = load_object(expectedNorth);
        ExpectEq(stagePath + "/12x9.c",
            southNeighbor->getExitDirections()["default"]["north"],
            stagePath + " reciprocal south boundary");
        ExpectEq(stagePath + "/12x0.c",
            northNeighbor->getExitDirections()["default"]["south"],
            stagePath + " reciprocal north boundary");
    }
}
