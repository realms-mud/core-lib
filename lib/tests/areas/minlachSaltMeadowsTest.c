//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

/////////////////////////////////////////////////////////////////////////////
void SaltMeadowsKeepsItsRoadAndAuthoredRoomBudget()
{
    string path =
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows";
    object region = load_object(path + "/region.c");
    object service = getService("region");
    int registered = 0;

    ExpectEq(25, region->xDimension(), path);
    ExpectEq(10, region->yDimension(), path);
    ExpectEq(3, region->regionLevel(), path);

    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping cell = region->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                object room = cell["environment"];
                string coordinate = sprintf("%dx%d", x, y);
                string description = room->short();
                string decorator = room->decoratorType(0);
                mapping snapshot = room->buildRoomSnapshot();

                registered++;
                ExpectTrue(stringp(description) &&
                    description != coordinate, coordinate);
                ExpectTrue(stringp(decorator), coordinate);
                ExpectEq(1, sizeof(snapshot["terrain"]) +
                    sizeof(snapshot["interior"]), coordinate);
                ExpectTrue(sizeof(snapshot["features"]) +
                    sizeof(snapshot["items"]) > 0, coordinate);
                string **icon = service->getMapIcon(region, decorator,
                    "none", "ascii");
                int hasInk = 0;
                ExpectEq(3, sizeof(icon), decorator);
                foreach (string *row in icon)
                {
                    ExpectEq(3, sizeof(row), decorator);
                    foreach (string section in row)
                    {
                        hasInk ||= section != " ";
                    }
                }
                ExpectTrue(hasInk, decorator);
            }
        }
    }

    ExpectEq(75, registered, path);
    ExpectEq("/areas/minlach/1x5.c",
        region->getEnvironment("12x9")->getExitDirections()["default"]
            ["south"], "Minlach entry");
    ExpectEq(
        "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x9.c",
        region->getEnvironment("12x0")->getExitDirections()["default"]
            ["north"], "tidal-marsh exit");
}

/////////////////////////////////////////////////////////////////////////////
void SaltMeadowsSitesHaveReciprocalEntrances()
{
    string root =
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows";
    object cellar = load_object(root + "/gull-cellar/region.c");
    object ruin = load_object(root + "/ninefold/region.c");

    ExpectTrue(objectp(cellar->getEnvironment("0x0")),
        "Gull Cellar entrance");
    ExpectEq(root + "/19x4.c",
        cellar->getEnvironment("0x0")->getExitDirections()["default"]
            ["west"], "Gull Cellar returns to dike");
    ExpectEq(root + "/gull-cellar/0x0.c",
        load_object(root + "/19x4.c")->getExitDirections()["default"]
            ["east"], "Dike enters Gull Cellar");
    ExpectTrue(objectp(ruin->getEnvironment("3x1")),
        "Ninefold final pan");
    ExpectEq(root + "/10x0.c",
        ruin->getEnvironment("0x0")->getExitDirections()["default"]
            ["south"], "Ninefold returns to the salt road");
    ExpectTrue(load_object(root + "/quests/the-tally-and-the-smoke.c")
        ->isValidQuest(), "Low Road quest hook");
}
