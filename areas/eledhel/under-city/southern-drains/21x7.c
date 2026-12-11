//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The channel beneath the eastern quay");
    addDecorator("ruined interior east-west hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "outfall-tide-schedule.c", "north");

    addExit("west", "/areas/eledhel/under-city/southern-drains/20x7.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/22x7.c");
}

/////////////////////////////////////////////////////////////////////////////
public void init()
{
    environment::init();

    if (objectp(this_player()) && present(this_player()))
    {
        tell_object(this_player(),
            load_object("/areas/eledhel/under-city/southern-drains/"
                "tideSchedule.c")->statusAt(time()));
    }
}
