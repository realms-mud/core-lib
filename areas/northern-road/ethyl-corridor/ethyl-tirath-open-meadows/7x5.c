//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/"
    "ethyl-tirath-open-meadows/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SE");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addItem("/lib/environment/items/objects/wooden-fence.c", "west");

    addClue("lower bank", "inspectLowerBank",
        "The runlet stays clear above the trough. Hoofprints have "
        "churned the lower bank into loose mud where the animals "
        "gather to drink, carrying silt into the water.");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/7x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x5.c");
}
