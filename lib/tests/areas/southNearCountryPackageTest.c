//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string South = "/areas/eledhel/";

void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

void RunSelectedTests()
{
    runSelectedTests(({
        "OeldhenFieldsAndBrackenHangerStayAuthoredAndConnected",
        "OeldhenWorkersAppearAtTheirCatalogWorksites",
        "ManorRoadBranchRepairsRemainReciprocal",
        "LlenwychSaltRoadSpurAndYardAreReciprocal",
        "CeledrathHasNoInlandApproachOrDuplicateYardExit"
    }));
}

void OeldhenFieldsAndBrackenHangerStayAuthoredAndConnected()
{
    object fields = load_object(South + "southern-rural/region.c");
    object hanger = load_object(
        South + "southwest-rural-one/bracken-hanger/region.c");

    ExpectEq(5, fields->xDimension());
    ExpectEq(10, fields->yDimension());
    ExpectEq(4, hanger->xDimension());
    ExpectEq(3, hanger->yDimension());
    int fieldRooms = 0;
    int hangerRooms = 0;
    for (int x = 0; x < fields->xDimension(); x++)
    {
        for (int y = 0; y < fields->yDimension(); y++)
        {
            mapping cell = fields->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                fieldRooms++;
                ExpectTrue(member(inherit_list(cell["environment"]),
                    "/lib/environment/generatedEnvironment.c") < 0,
                    cell["name"]);
            }
        }
    }
    ExpectEq(25, fieldRooms);
    for (int x = 0; x < hanger->xDimension(); x++)
    {
        for (int y = 0; y < hanger->yDimension(); y++)
        {
            mapping cell = hanger->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                hangerRooms++;
            }
        }
    }
    ExpectEq(12, hangerRooms);
    ExpectEq("/areas/eledhel/southwest-rural-one/15x1.c",
        load_object(South + "southwest-rural-one/bracken-hanger/0x0.c")
            ->getExitDirections()["default"]["west"]);
    ExpectEq(South + "southwest-rural-one/bracken-hanger/0x0.c",
        load_object(South + "southwest-rural-one/15x1.c")
            ->getExitDirections()["default"]["west"]);
}

void ManorRoadBranchRepairsRemainReciprocal()
{
    object southwestOne = load_object(
        South + "southwest-rural-one/region.c");
    object southwestTwo = load_object(
        South + "southwest-rural-two/region.c");
    object roadEnd = load_object(South + "southwest-rural-two/0x2.c");
    object branch = load_object(South + "southwest-rural-two/1x2.c");
    object bend = load_object(South + "southwest-rural-two/1x3.c");

    int oneRooms = 0;
    for (int x = 0; x < southwestOne->xDimension(); x++)
    {
        for (int y = 0; y < southwestOne->yDimension(); y++)
        {
            mapping cell = southwestOne->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                oneRooms++;
            }
        }
    }
    int twoRooms = 0;
    for (int x = 0; x < southwestTwo->xDimension(); x++)
    {
        for (int y = 0; y < southwestTwo->yDimension(); y++)
        {
            mapping cell = southwestTwo->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                twoRooms++;
            }
        }
    }
    ExpectEq(44, oneRooms);
    ExpectEq(43, twoRooms);
    ExpectEq(South + "south-rural-route-01/0x2.c",
        roadEnd->getExitDirections()["default"]["east"]);
    ExpectEq(South + "southwest-rural-two/1x2.c",
        roadEnd->getExitDirections()["default"]["north"]);
    ExpectEq(2, sizeof(roadEnd->getExitDirections()["default"]));
    ExpectEq(South + "southwest-rural-two/0x2.c",
        branch->getExitDirections()["default"]["south"]);
    ExpectEq(South + "southwest-rural-two/1x2.c",
        load_object(South + "southwest-rural-two/0x2.c")
            ->getExitDirections()["default"]["north"]);
    ExpectEq(South + "southwest-rural-two/1x3.c",
        branch->getExitDirections()["default"]["east"]);
    ExpectEq(2, sizeof(branch->getExitDirections()["default"]));
    ExpectEq(South + "southwest-rural-two/1x2.c",
        bend->getExitDirections()["default"]["west"]);
    ExpectEq(South + "southwest-rural-two/1x4.c",
        bend->getExitDirections()["default"]["north"]);
    ExpectEq(South + "southwest-rural-two/1x3.c",
        load_object(South + "southwest-rural-two/1x4.c")
            ->getExitDirections()["default"]["south"]);
    ExpectEq(2, sizeof(bend->getExitDirections()["default"]));
}

void OeldhenWorkersAppearAtTheirCatalogWorksites()
{
    object office = load_object(
        South + "estates/oeldhen/manor-interior/1x1.c");
    object seedShed = load_object(
        South + "estates/oeldhen/grounds/3x2.c");
    object iceHouse = load_object(
        South + "estates/oeldhen/ice-house/0x0.c");
    mapping residents = ([]);
    residents[South + "southern-rural/2x0.c"] = "Hesk Abernay";
    residents[South + "southern-rural/0x3.c"] = "Mother Abbet";
    residents[South + "southern-rural/1x3.c"] = "Sissel";
    residents[South + "southern-rural/1x6.c"] = "Abel Crouch";
    residents[South + "southern-rural/2x6.c"] = "Lise Varrow";
    residents[South + "southern-rural/3x6.c"] = "Ilse Morrow";
    residents[South + "southern-rural/3x7.c"] = "Hobb Reddy";
    residents[South + "southern-rural/3x8.c"] = "Dace Ambry";
    residents[South + "southern-rural/0x1.c"] = "Wilmot Gatch";
    residents[South + "southern-rural/0x6.c"] = "Old Pell";
    residents[South + "southern-rural/1x7.c"] = "Tam Feather";
    residents[South + "southern-rural/0x7.c"] = "Brother Caddock";
    residents[South + "estates/oeldhen/manor-interior/1x1.c"] = "Tavren";

    foreach (string path, string name in residents)
    {
        object room = clone_object(path);
        move_object(Player, room);
        int found = 0;
        foreach (object resident in all_inventory(room))
        {
            if (resident != Player &&
                function_exists("isRealizationOfNpc", resident) &&
                resident->isRealizationOfNpc())
            {
                if (resident->id(name))
                {
                    found++;
                    Spawned += ({ resident });
                }
            }
        }
        ExpectEq(1, found, path);
        Harvested += ({ room });
    }
    ExpectTrue(office->isEnvironmentalElement("ledger desk"),
        "Oeldhen office has ledger desk");
    ExpectEq(South + "estates/oeldhen/ice-house/0x0.c",
        seedShed->getExitDirections()["default"]["north"]);
    ExpectEq(South + "estates/oeldhen/grounds/3x2.c",
        iceHouse->getExitDirections()["default"]["south"]);
}

void LlenwychSaltRoadSpurAndYardAreReciprocal()
{
    object road = load_object(South + "south-rural-route-02/12x2.c");
    object track = load_object(
        South + "estates/llenwych/grounds/0x2.c");
    object yard = load_object(
        South + "estates/llenwych/grounds/2x2.c");
    object northYard = load_object(
        South + "estates/llenwych/grounds/2x1.c");
    object manor = load_object(
        South + "estates/llenwych/manor-interior/2x0.c");

    ExpectEq(South + "estates/llenwych/grounds/0x2.c",
        road->getExitDirections()["default"]["south"]);
    ExpectEq(South + "south-rural-route-02/12x2.c",
        track->getExitDirections()["default"]["north"]);
    ExpectEq(South + "estates/llenwych/grounds/2x1.c",
        yard->getExitDirections()["default"]["north"]);
    ExpectEq(South + "estates/llenwych/grounds/2x2.c",
        northYard->getExitDirections()["default"]["south"]);
    ExpectEq(South + "estates/llenwych/manor-interior/2x0.c",
        yard->getExitDirections()["default"]["south"]);
    ExpectEq(South + "estates/llenwych/grounds/2x2.c",
        manor->getExitDirections()["default"]["north"]);
    ExpectEq(4, sizeof(yard->getExitDirections()["default"]));
}

void CeledrathHasNoInlandApproachOrDuplicateYardExit()
{
    object inland = load_object(South + "southwest-rural-three/20x3.c");
    object entry = load_object(South + "estates/celedrath/grounds/0x2.c");
    object yard = load_object(South + "estates/celedrath/grounds/2x2.c");
    object northYard = load_object(
        South + "estates/celedrath/grounds/2x1.c");
    object manor = load_object(
        South + "estates/celedrath/manor-interior/2x0.c");

    ExpectTrue(!member(inland->getExitDirections()["default"], "west"),
        "Celedrath has no inland approach");
    ExpectEq(South + "estates/celedrath/grounds/1x2.c",
        entry->getExitDirections()["default"]["west"]);
    ExpectEq(South + "estates/celedrath/grounds/2x1.c",
        yard->getExitDirections()["default"]["north"]);
    ExpectEq(South + "estates/celedrath/grounds/2x2.c",
        northYard->getExitDirections()["default"]["south"]);
    ExpectEq(South + "estates/celedrath/manor-interior/2x0.c",
        yard->getExitDirections()["default"]["south"]);
    ExpectEq(South + "estates/celedrath/grounds/2x2.c",
        manor->getExitDirections()["default"]["north"]);
    ExpectEq(4, sizeof(yard->getExitDirections()["default"]));
}
