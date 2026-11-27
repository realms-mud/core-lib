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
        "Route10RoomsAreHandAuthoredAndReciprocallyConnected",
        "Route10HasForageAndTheSharedPastureInvestigation"
    }));
}

void Route10RoomsAreHandAuthoredAndReciprocallyConnected()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-10/region.c");
    string first = "/areas/eledhel/south-rural-route-10/0x2.c";
    string last = "/areas/eledhel/south-rural-route-10/24x2.c";

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq(first,
        region->coordinateToMapping(0, 2)["name"]);
    ExpectEq(last,
        region->coordinateToMapping(24, 2)["name"]);

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf(
            "/areas/eledhel/south-rural-route-10/%dx2.c", x);
        object room = load_object(path);
        string west = x ?
            sprintf("/areas/eledhel/south-rural-route-10/%dx2.c", x - 1) :
            "/areas/eledhel/south-rural-route-09/24x2.c";
        string east = x < 24 ?
            sprintf("/areas/eledhel/south-rural-route-10/%dx2.c", x + 1) :
            "/areas/eledhel/south-rural-route-11/0x2.c";
        mapping exits = room->getExitDirections()["default"];

        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0,
            "direct environment inheritance: " + path);
        ExpectEq(-1, member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c"), path);
        ExpectEq(2, sizeof(exits), path);
        ExpectEq(west, exits["west"], path);
        ExpectEq(east, exits["east"], path);
        ExpectEq("village east-west road", room->decoratorType(0), path);
        ExpectTrue(sizeof(room->buildRoomSnapshot()["features"]) > 0, path);

        string **icon = getService("region")->getMapIcon(region,
            room->decoratorType(0), "none", "ascii");
        string rendered = "";
        foreach (string *row in icon)
        {
            rendered += implode(row, "");
        }
        ExpectTrue(rendered != "         ",
            "known map decorator renders: " + path);
    }

    ExpectEq("/areas/eledhel/south-rural-route-09/24x2.c",
        load_object(first)->getExitDirections()["default"]["west"]);
    ExpectEq(first,
        load_object("/areas/eledhel/south-rural-route-09/24x2.c")->
            getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/south-rural-route-11/0x2.c",
        load_object(last)->getExitDirections()["default"]["east"]);
    ExpectEq(last,
        load_object("/areas/eledhel/south-rural-route-11/0x2.c")->
            getExitDirections()["default"]["west"]);
}

void Route10HasForageAndTheSharedPastureInvestigation()
{
    object verge = load_object(
        "/areas/eledhel/south-rural-route-10/6x2.c");
    object cart = clone_object(
        "/areas/eledhel/south-rural-route-10/18x2.c");
    int foundCarter = 0;

    move_object(Player, verge);
    ExpectSubStringMatch("raspberry",
        lower_case(verge->harvestStatistics(Player)),
        "raspberry forage is listed");

    Harvested += ({ cart });
    move_object(Player, cart);
    foreach (object resident in all_inventory(cart))
    {
        if (resident != Player && resident->id("Naethwen"))
        {
            foundCarter = 1;
            ExpectTrue(resident->hasTopic("the cart") > -1,
                "Naethwen discusses the broken cart");
            ExpectTrue(resident->hasTopic("the market count") > -1,
                "Naethwen explains the market tally");
            Spawned += ({ resident });
        }
    }
    ExpectTrue(foundCarter, "Naethwen appears beside the cart");
    ExpectTrue(cart->isEnvironmentalElement("broken cart"),
        "the broken cart is present");
}
