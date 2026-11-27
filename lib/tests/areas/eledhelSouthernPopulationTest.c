//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({
        "SouthernStreetsAndDocksHaveConversationalResidents",
        "HarborResidentsUseHumanFishingPersonas"
    }));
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

void SouthernStreetsAndDocksHaveConversationalResidents()
{
    string *roomPaths = ({
        "/areas/eledhel/southern-city/1x2.c",
        "/areas/eledhel/southern-city/1x4.c",
        "/areas/eledhel/southern-city/1x6.c",
        "/areas/eledhel/southern-city/1x8.c",
        "/areas/eledhel/southern-city/2x1.c",
        "/areas/eledhel/southern-city/2x5.c",
        "/areas/eledhel/southern-city/2x8.c",
        "/areas/eledhel/southern-city/3x2.c",
        "/areas/eledhel/southern-city/3x5.c",
        "/areas/eledhel/southern-city/3x8.c",
        "/areas/eledhel/southern-city/4x2.c",
        "/areas/eledhel/southern-city/4x5.c",
        "/areas/eledhel/southern-city/4x8.c",
        "/areas/eledhel/southern-city/5x2.c",
        "/areas/eledhel/southern-city/5x5.c",
        "/areas/eledhel/southern-city/11x2.c",
        "/areas/eledhel/southern-city/11x5.c",
        "/areas/eledhel/southern-city/wainwright/0x1.c",
        "/areas/eledhel/southern-city/12x1.c",
        "/areas/eledhel/southern-city/12x2.c",
        "/areas/eledhel/southern-city/12x5.c",
        "/areas/eledhel/southern-city/12x6.c",
        "/areas/eledhel/southern-city/12x7.c",
        "/areas/eledhel/southern-city/13x2.c",
        "/areas/eledhel/southern-city/14x2.c",
        "/areas/eledhel/southern-city/14x5.c",
        "/areas/eledhel/southern-city/14x6.c",
        "/areas/eledhel/southern-city/14x7.c",
        "/areas/eledhel/southern-city/14x8.c",
        "/areas/eledhel/southern-city/14x9.c",
        "/areas/eledhel/southern-city/15x2.c",
        "/areas/eledhel/southern-city/15x5.c",
        "/areas/eledhel/southern-city/16x1.c",
        "/areas/eledhel/southern-city/inn/0x1.c",
        "/areas/eledhel/southern-city/16x3.c",
        "/areas/eledhel/southern-city/16x4.c",
        "/areas/eledhel/southern-city/16x5.c",
        "/areas/eledhel/southern-city/17x1.c",
        "/areas/eledhel/southern-city/17x2.c",
        "/areas/eledhel/southern-city/17x5.c",
        "/areas/eledhel/southern-city/20x2.c",
        "/areas/eledhel/southern-city/20x3.c",
        "/areas/eledhel/southern-city/20x4.c",
        "/areas/eledhel/southern-city/21x2.c",
        "/areas/eledhel/southern-city/21x3.c",
        "/areas/eledhel/southern-city/21x4.c",
        "/areas/eledhel/southern-city/22x2.c",
        "/areas/eledhel/southern-city/22x3.c",
        "/areas/eledhel/southern-city/22x4.c",
        "/areas/eledhel/southern-city/23x2.c",
        "/areas/eledhel/southern-city/23x3.c",
        "/areas/eledhel/southern-city/23x4.c",
        "/areas/eledhel/southern-city/13x6.c",
        "/areas/eledhel/southern-city/16x2.c",
        "/areas/eledhel/southern-city/18x2.c",
        "/areas/eledhel/southern-city/11x6.c",
        "/areas/eledhel/southern-city/11x7.c",
        "/areas/eledhel/southern-city/11x8.c",
        "/areas/eledhel/southern-city/11x9.c",
        "/areas/eledhel/southern-city/13x8.c",
        "/areas/eledhel/southern-city/13x9.c"
    });
    string *residentNames = ({
        "Dunnet", "Elset",         "Faren", "market shopper", "", "Jalen",
        "Kaelin", "Lethan", "Miral", "Norien", "", "Paven",
        "Rethen", "", "", "Verran", "Daina", "Halwen",
        "Odrel Vanne", "Carn", "", "Mellen", "Neral", "Ossen",
        "", "Quelan", "Rinan", "Soren", "Gessa Rook", "Urian",
        "Veler", "Weryn", "", "Zoran", "market shopper", "Brann",
        "", "Deyra", "Eland", "Taren", "Grevan", "Hob",
        "Iveron", "Jask", "Keryn", "Luvain", "Aedran", "Beryn",
        "Cira", "Dalon", "Eryth", "Faler", "Telya", "Fethil",
        "Irielle", "Lorian", "Aubret", "Ysolt Brack", "Peryn",
        "Old Cobb", "Dace"
    });
    string *residentRaces = ({
        "human", "maegenstryd", "human", "maegenstryd", "maegenstryd",
        "human", "maegenstryd", "maegenstryd", "elf", "maegenstryd",
        "human", "maegenstryd", "human", "maegenstryd", "human",
        "maegenstryd", "human", "maegenstryd", "human", "human",
        "", "human", "maegenstryd", "human", "",
        "halfling", "human", "maegenstryd", "human", "maegenstryd",
        "human", "maegenstryd", "human", "maegenstryd", "human",
        "maegenstryd", "human", "maegenstryd", "human", "human",
        "human", "maegenstryd", "human", "maegenstryd", "human",
        "maegenstryd", "maegenstryd", "human", "elf", "human", "dwarf",
        "halfling", "dwarf", "maegenstryd", "maegenstryd",
        "maegenstryd", "human", "human", "maegenstryd", "human",
        "human"
    });
    string *topics = ({
        "bread deliveries", "courier routes", "pottery", "market list",
        "street lamps", "tailoring", "water delivery", "watch patrol",
        "fresh herbs", "baking", "messages", "masonry",
        "brewery deliveries", "", "old voyages",
        "cart loading", "herbal remedies", "wheel repairs", "gate chits",
        "cart traffic", "", "glass handling", "pottery purchases",
        "dye lots", "", "market carts", "wheelwright",
        "spice packets", "provisions list", "street trade", "forge orders",
        "bowstrings", "shop watch", "inn directions", "market purchases",
        "cart routes", "harbor road", "household goods", "cloth sales",
        "old voyages", "cargo tally", "loading berth", "fish catch",
        "net repair", "skiff berths", "ship water", "rigging",
        "fish baskets", "crew supplies", "quay watch", "barrel repair",
        "berth records", "jewelry work", "watch patrol", "street lamps",
        "engraving", "glass orders", "dye batches", "cloth orders",
        "pottery", "boat frames"
    });

    ExpectEq(61, sizeof(roomPaths));
    ExpectEq(sizeof(roomPaths), sizeof(residentNames));
    ExpectEq(sizeof(roomPaths), sizeof(residentRaces));
    ExpectEq(sizeof(roomPaths), sizeof(topics));

    for (int index = 0; index < sizeof(roomPaths); index++)
    {
        object room = clone_object(roomPaths[index]);
        object resident = 0;
        Harvested += ({ room });
        move_object(Player, room);

        foreach (object candidate in all_inventory(room))
        {
            if (sizeof(residentNames[index]) && candidate != Player &&
                candidate->id(residentNames[index]))
            {
                resident = candidate;
            }
        }

        if (sizeof(residentNames[index]))
        {
            ExpectTrue(objectp(resident), residentNames[index]);
            if (objectp(resident))
            {
                ExpectEq(residentRaces[index], resident->Race(),
                    sprintf("%s race", residentNames[index]));
                ExpectTrue(resident->hasTopic(topics[index]) > -1,
                    sprintf("%s conversation topic", residentNames[index]));
                Spawned += ({ resident });
            }
        }

    }
}

void HarborResidentsUseHumanFishingPersonas()
{
    string *residents = ({
        "/areas/eledhel/southern-city/characters/docks/beryn.c",
        "/areas/eledhel/southern-city/characters/docks/cira.c",
        "/areas/eledhel/southern-city/characters/docks/halen.c",
        "/areas/eledhel/southern-city/characters/docks/iveron.c",
        "/areas/eledhel/southern-city/characters/docks/jask.c",
        "/areas/eledhel/southern-city/characters/docks/keryn.c",
        "/areas/eledhel/southern-city/characters/docks/luvain.c",
        "/areas/eledhel/southern-city/characters/streets/taren.c"
    });

    foreach (string residentPath in residents)
    {
        object resident = clone_object(residentPath);
        ExpectEq("fisherman", resident->persona(), residentPath);
        Spawned += ({ resident });
    }
}
