//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({ "CraftRowWorkshopsHaveKeepersAndReciprocalDoors" }));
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

void CraftRowWorkshopsHaveKeepersAndReciprocalDoors()
{
    object city = load_object(
        "/areas/eledhel/southern-city/southern-city.c");
    object street6 = clone_object("/areas/eledhel/southern-city/12x6.c");
    object street7 = clone_object("/areas/eledhel/southern-city/12x7.c");
    object street8 = clone_object("/areas/eledhel/southern-city/12x8.c");
    object street9 = clone_object("/areas/eledhel/southern-city/12x9.c");
    object oldLorianRoom =
        clone_object("/areas/eledhel/southern-city/12x5.c");
    object oldPerynRoom =
        clone_object("/areas/eledhel/southern-city/14x2.c");
    object engraver = clone_object("/areas/eledhel/southern-city/11x6.c");
    object glassblower = clone_object("/areas/eledhel/southern-city/11x7.c");
    object dyer = clone_object("/areas/eledhel/southern-city/11x8.c");
    object weaver = clone_object("/areas/eledhel/southern-city/11x9.c");
    object potter = clone_object("/areas/eledhel/southern-city/13x8.c");
    object carpenter = clone_object("/areas/eledhel/southern-city/13x9.c");
    object lorian = findResident(engraver, "Lorian");
    object aubret = findResident(glassblower, "Aubret");
    object ysolt = findResident(dyer, "Ysolt Brack");
    object peryn = findResident(weaver, "Peryn");
    object cobb = findResident(potter, "Old Cobb");
    object dace = findResident(carpenter, "Dace");
    string *coordinates = ({
        "11x6", "11x7", "11x8", "11x9", "13x8", "13x9"
    });

    foreach (string coordinate in coordinates)
    {
        ExpectTrue(objectp(city->getEnvironment(coordinate)), coordinate);
    }

    ExpectEq("/areas/eledhel/southern-city/11x6.c",
        street6->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/12x6.c",
        engraver->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/11x7.c",
        street7->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/12x7.c",
        glassblower->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/11x8.c",
        street8->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/13x8.c",
        street8->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/12x8.c",
        potter->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/11x9.c",
        street9->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/13x9.c",
        street9->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/12x9.c",
        carpenter->getExitDirections()["default"]["west"]);

    ExpectTrue(engraver->isEnvironmentalElement("workbench"));
    ExpectTrue(glassblower->isEnvironmentalElement("glass furnace"));
    ExpectTrue(dyer->isEnvironmentalElement("dye vat"));
    ExpectTrue(weaver->isEnvironmentalElement("loom"));
    ExpectTrue(potter->isEnvironmentalElement("potters wheel"));
    ExpectTrue(potter->isEnvironmentalElement("kiln"));
    ExpectTrue(carpenter->isEnvironmentalElement("pit saw"));
    ExpectTrue(carpenter->isEnvironmentalElement("saw horse"));

    ExpectTrue(objectp(lorian));
    ExpectTrue(lorian->hasTopic("engraving") > -1);
    ExpectTrue(objectp(aubret));
    ExpectTrue(aubret->hasTopic("glass orders") > -1);
    ExpectTrue(objectp(ysolt));
    ExpectTrue(ysolt->hasTopic("dye batches") > -1);
    ExpectTrue(objectp(peryn));
    ExpectTrue(peryn->hasTopic("cloth orders") > -1);
    ExpectTrue(objectp(cobb));
    ExpectTrue(cobb->hasTopic("pottery") > -1);
    ExpectTrue(objectp(dace));
    ExpectTrue(dace->hasTopic("boat frames") > -1);
    ExpectFalse(objectp(findResident(oldLorianRoom, "Lorian")));
    ExpectFalse(objectp(findResident(oldPerynRoom, "Peryn")));

    Harvested += ({
        city, street6, street7, street8, street9, oldLorianRoom,
        oldPerynRoom, engraver, glassblower, dyer, weaver, potter,
        carpenter
    });
    Spawned += ({ lorian, aubret, ysolt, peryn, cobb, dace });
}
