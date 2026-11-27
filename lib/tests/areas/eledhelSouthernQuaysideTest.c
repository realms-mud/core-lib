//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({ "QuaysideShopsKeepTheirBackRoomsAndKeepers" }));
}

void Setup()
{
    Region = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Harvested = ({});
    Spawned = ({});
}

private object findResident(object room, string name)
{
    object found = 0;

    foreach (object inhabitant in all_inventory(room))
    {
        if (inhabitant != Player && inhabitant->id(name))
        {
            found = inhabitant;
        }
    }
    return found;
}

void QuaysideShopsKeepTheirBackRoomsAndKeepers()
{
    object city = clone_object(
        "/areas/eledhel/southern-city/southern-city.c");
    object street8 = clone_object(
        "/areas/eledhel/southern-city/20x8.c");
    object street9 = clone_object(
        "/areas/eledhel/southern-city/20x9.c");
    object chandler = clone_object(
        "/areas/eledhel/southern-city/21x8.c");
    object grocer = clone_object(
        "/areas/eledhel/southern-city/21x9.c");
    object chandlerStores = clone_object(
        "/areas/eledhel/southern-city/22x8.c");
    object grocerPantry = clone_object(
        "/areas/eledhel/southern-city/22x9.c");
    object merrit = findResident(chandler, "Merrit");
    object gessa = findResident(grocer, "Gessa Rook");
    int hasCanvas = 0;
    int hasHemp = 0;

    foreach (string coordinate in ({
        "21x8", "21x9", "22x8", "22x9"
    }))
    {
        ExpectTrue(objectp(city->getEnvironment(coordinate)), coordinate);
    }

    ExpectEq("/areas/eledhel/southern-city/21x8.c",
        street8->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/20x8.c",
        chandler->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/22x8.c",
        chandler->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/21x8.c",
        chandlerStores->getExitDirections()["default"]["west"]);

    ExpectEq("/areas/eledhel/southern-city/21x9.c",
        street9->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/20x9.c",
        grocer->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/22x9.c",
        grocer->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/21x9.c",
        grocerPantry->getExitDirections()["default"]["west"]);

    ExpectTrue(chandler->isEnvironmentalElement("coiled rope"));
    ExpectTrue(chandlerStores->isEnvironmentalElement("sail bundle"));
    ExpectTrue(grocer->isEnvironmentalElement("table"));
    ExpectTrue(grocerPantry->isEnvironmentalElement("barrel"));
    ExpectFalse(objectp(findResident(chandler, "Ysse Harrow")));
    ExpectFalse(objectp(findResident(grocer, "Ysse Harrow")));
    ExpectTrue(objectp(chandler->getShop()));
    ExpectTrue(objectp(grocer->getShop()));
    if (objectp(chandler->getShop()))
    {
        ExpectEq("The Chandlery", chandler->getShop()->name());
        foreach (string key, mapping item in
            chandler->getShop()->storeInventory())
        {
            if (item["name"] == "Canvas")
            {
                hasCanvas = 1;
            }
            if (item["name"] == "Hemp")
            {
                hasHemp = 1;
            }
        }
    }
    ExpectTrue(hasCanvas);
    ExpectTrue(hasHemp);
    if (objectp(grocer->getShop()))
    {
        ExpectEq("The Rook Family Grocer", grocer->getShop()->name());
    }

    ExpectTrue(objectp(merrit));
    if (objectp(merrit))
    {
        ExpectTrue(merrit->hasTopic("ship stores") > -1);
        ExpectTrue(merrit->hasTopic("Lirwen") > -1);
        Spawned += ({ merrit });
    }
    ExpectTrue(objectp(gessa));
    if (objectp(gessa))
    {
        ExpectTrue(gessa->hasTopic("family provisions") > -1);
        ExpectTrue(gessa->hasTopic("fair measure") > -1);
        Spawned += ({ gessa });
    }

    Harvested += ({
        city, street8, street9, chandler, grocer, chandlerStores,
        grocerPantry
    });
}
