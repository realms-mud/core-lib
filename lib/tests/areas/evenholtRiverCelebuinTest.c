//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({
        "RiverCelebuinKeepsItsRoomCountAndReciprocalLinks",
        "GravelBarCampHasItsResidentsAndStoryDetails"
    }));
}

void Setup()
{
    Region = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("rivercelebuintest");
    Player.addCommands();
    Player.colorConfiguration("none");
    Harvested = ({});
    Spawned = ({});
}

void RiverCelebuinKeepsItsRoomCountAndReciprocalLinks()
{
    object region = clone_object(
        "/areas/evenholt/river-celebuin/region.c");
    mapping reverseDirection = ([
        "north":"south",
        "south":"north",
        "east":"west",
        "west":"east"
    ]);
    string *directions = ({ "north", "south", "east", "west" });
    int registeredRooms = 0;

    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping coordinate = region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                object room = coordinate["environment"];
                mapping exits = room->getExitDirections()["default"];
                registeredRooms++;

                foreach (string direction in directions)
                {
                    string destination = exits[direction];
                    if (stringp(destination) &&
                        strstr(destination,
                            "/areas/evenholt/river-celebuin/") == 0)
                    {
                        object neighbor = load_object(destination);
                        ExpectEq(room->environmentName() + ".c",
                            neighbor->getExitDirections()["default"]
                                [reverseDirection[direction]],
                            destination);
                    }
                }
            }
        }
    }

    ExpectEq(31, registeredRooms);
    ExpectEq(11, region->regionLevel());
    ExpectEq("/areas/evenholt/grounds/24x2.c",
        region->getEnvironment("0x4")
            ->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/evenholt/river-celebuin/0x4.c",
        load_object("/areas/evenholt/grounds/24x2.c")
            ->getExitDirections()["default"]["east"]);
    destruct(region);
}

void GravelBarCampHasItsResidentsAndStoryDetails()
{
    object camp = clone_object(
        "/areas/evenholt/river-celebuin/11x4.c");
    object tally = clone_object(
        "/areas/evenholt/river-celebuin/12x4.c");
    int foundDorran = 0;
    int foundMiri = 0;

    Harvested += ({ camp, tally });
    move_object(Player, camp);
    foreach (object resident in all_inventory(camp))
    {
        if (resident != Player && resident->id("Dorran"))
        {
            foundDorran++;
            Spawned += ({ resident });
        }
    }

    move_object(Player, tally);
    foreach (object resident in all_inventory(tally))
    {
        if (resident != Player && resident->id("Miri"))
        {
            foundMiri++;
            Spawned += ({ resident });
        }
    }

    ExpectEq(1, foundDorran);
    ExpectEq(1, foundMiri);
    ExpectTrue(camp->isEnvironmentalElement("smoke rack"));
    ExpectTrue(camp->isEnvironmentalElement("fishing net"));
    ExpectTrue(tally->isEnvironmentalElement("stone tally"));
    ExpectEq("/areas/evenholt/river-celebuin/12x4.c",
        camp->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/evenholt/river-celebuin/11x4.c",
        tally->getExitDirections()["default"]["west"]);
}
