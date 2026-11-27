//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({ "EvenholtLimestoneCavesAddTheGalleryAndShelf" }));
}

void Setup()
{
    Region = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("limestonecavestest");
    Player.addCommands();
    Player.colorConfiguration("none");
    Harvested = ({});
    Spawned = ({});
}

void EvenholtLimestoneCavesAddTheGalleryAndShelf()
{
    object region = clone_object(
        "/areas/evenholt/limestone-caves/region.c");
    object entrance = region->getEnvironment("0x0");
    object lake = region->getEnvironment("2x1");
    object gallery = region->getEnvironment("2x0");
    object shelf = region->getEnvironment("3x0");
    object stream = region->getEnvironment("3x1");
    int registeredRooms = 0;

    ExpectEq(8, region->regionLevel());
    ExpectEq(5, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectTrue(entrance->isEnvironmentalElement("notice board"));
    ExpectTrue(strstr(entrance->short(), "cold water") >= 0);

    ExpectTrue(gallery->isEnvironmentalElement("calcite rib"));
    ExpectTrue(shelf->isEnvironmentalElement("stream"));
    ExpectTrue(strstr(shelf->short(), "crayfish") >= 0);
    ExpectEq("/areas/evenholt/limestone-caves/2x0.c",
        lake->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/evenholt/limestone-caves/2x1.c",
        gallery->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/evenholt/limestone-caves/3x0.c",
        gallery->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/evenholt/limestone-caves/2x0.c",
        shelf->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/evenholt/limestone-caves/3x1.c",
        shelf->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/evenholt/limestone-caves/3x0.c",
        stream->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/evenholt/limestone-caves/1x1.c",
        lake->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/evenholt/limestone-caves/2x2.c",
        lake->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/evenholt/limestone-caves/3x2.c",
        stream->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/evenholt/limestone-caves/4x1.c",
        stream->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/evenholt/limestone-caves/1x0.c",
        entrance->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/evenholt/grounds/20x0.c",
        entrance->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/evenholt/grounds/24x2.c",
        region->getEnvironment("4x0")
            ->getExitDirections()["default"]["east"]);

    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping coordinate = region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                registeredRooms++;
            }
        }
    }

    ExpectEq(11, registeredRooms);
    validateAuthoredRegions(({
        "/areas/evenholt/limestone-caves/region.c"
    }));
    destruct(region);
}
