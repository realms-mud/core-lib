//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

object City;
object CopyistsRow;
object PhysicGarden;

void Init()
{
    selectTestMethods(({
        "CopyistsRowUsesSevenStreetEntrances",
        "PhysicGardenConnectsToItsStreetAndKeepsItsFeatures",
        "CopyistsHaveServiceTopics"
    }));
}

void Setup()
{
    City = load_object("/areas/eledhel/southern-city/southern-city.c");
    CopyistsRow = load_object(
        "/areas/eledhel/southern-city/copyists-row/region.c");
    PhysicGarden = load_object(
        "/areas/eledhel/southern-city/physic-garden/region.c");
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

void CopyistsRowUsesSevenStreetEntrances()
{
    string *streetCoordinates = ({
        "2x5", "4x5", "5x5", "2x8", "3x8", "4x8", "5x8"
    });
    string *streetDirections = ({
        "north", "north", "north", "south", "south", "south", "south"
    });
    string *roomCoordinates = ({
        "0x0", "1x0", "2x0", "0x1", "1x1", "2x1", "3x1"
    });
    string *roomDirections = ({
        "south", "south", "south", "north", "north", "north", "north"
    });
    string *roomPaths = ({
        "/areas/eledhel/southern-city/copyists-row/0x0.c",
        "/areas/eledhel/southern-city/copyists-row/1x0.c",
        "/areas/eledhel/southern-city/copyists-row/2x0.c",
        "/areas/eledhel/southern-city/copyists-row/0x1.c",
        "/areas/eledhel/southern-city/copyists-row/1x1.c",
        "/areas/eledhel/southern-city/copyists-row/2x1.c",
        "/areas/eledhel/southern-city/copyists-row/3x1.c"
    });

    ExpectEq(4, CopyistsRow->xDimension());
    ExpectEq(2, CopyistsRow->yDimension());
    for (int index = 0; index < sizeof(streetCoordinates); index++)
    {
        object street = City->getEnvironment(streetCoordinates[index]);
        object room = clone_object(roomPaths[index]);
        Harvested += ({ room });

        ExpectTrue(objectp(street), streetCoordinates[index]);
        ExpectTrue(objectp(CopyistsRow->getEnvironment(roomCoordinates[index])),
            roomCoordinates[index]);
        if (objectp(street) && objectp(room))
        {
            ExpectEq(roomPaths[index],
                street->getExitDirections()["default"]
                    [streetDirections[index]],
                streetCoordinates[index]);
            ExpectEq("/areas/eledhel/southern-city/" +
                streetCoordinates[index] + ".c",
                room->getExitDirections()["default"]
                    [roomDirections[index]],
                roomCoordinates[index]);

            if (roomCoordinates[index] == "0x0")
            {
                object jorren = findResident(room, "Jorren Pike");
                ExpectTrue(room->isEnvironmentalElement("scribe's desk"));
                ExpectTrue(objectp(jorren));
                if (objectp(jorren))
                {
                    Spawned += ({ jorren });
                }
            }
            else if (roomCoordinates[index] == "1x1")
            {
                object rossen = findResident(room, "Rossen Vale");
                ExpectTrue(objectp(rossen));
                if (objectp(rossen))
                {
                    Spawned += ({ rossen });
                }
            }
        }
    }
}

void PhysicGardenConnectsToItsStreetAndKeepsItsFeatures()
{
    object street = City->getEnvironment("3x5");
    object gate = clone_object(
        "/areas/eledhel/southern-city/physic-garden/0x0.c");
    object sundialRoom = clone_object(
        "/areas/eledhel/southern-city/physic-garden/1x0.c");
    object dampBed = clone_object(
        "/areas/eledhel/southern-city/physic-garden/1x1.c");
    Harvested += ({ gate, sundialRoom, dampBed });

    ExpectEq(2, PhysicGarden->xDimension());
    ExpectEq(2, PhysicGarden->yDimension());
    ExpectTrue(objectp(street));
    if (objectp(street))
    {
        ExpectEq("/areas/eledhel/southern-city/physic-garden/0x0.c",
            street->getExitDirections()["default"]["north"]);
    }
    ExpectEq("/areas/eledhel/southern-city/3x5.c",
        gate->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/physic-garden/1x0.c",
        gate->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/physic-garden/1x1.c",
        sundialRoom->getExitDirections()["default"]["north"]);
    ExpectTrue(sundialRoom->isEnvironmentalElement("sundial"));
    ExpectTrue(dampBed->isEnvironmentalElement("physic herb beds"));
    ExpectTrue(objectp(PhysicGarden->getEnvironment("1x1")));
}

void CopyistsHaveServiceTopics()
{
    object jorren = clone_object(
        "/areas/eledhel/southern-city/copyists-row/characters/"
        "jorren-pike.c");
    object rossen = clone_object(
        "/areas/eledhel/southern-city/copyists-row/characters/"
        "rossen-vale.c");
    Spawned += ({ jorren, rossen });

    ExpectTrue(jorren->hasTopic("copying service") > -1);
    ExpectTrue(rossen->hasTopic("book repair") > -1);
}
