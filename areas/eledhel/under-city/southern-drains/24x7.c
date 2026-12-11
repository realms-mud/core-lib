//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The barred outfall beneath Pier Two");
    addDecorator("ruined interior west wall entry");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "outfall-bars.c", "east");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "outfall-tide-marks.c", "north");

    addExit("west", "/areas/eledhel/under-city/southern-drains/23x7.c");
}

/////////////////////////////////////////////////////////////////////////////
public int moveFromIsAllowed(object user, object fromLocation)
{
    object tideSchedule = load_object(
        "/areas/eledhel/under-city/southern-drains/tideSchedule.c");
    string source = objectp(fromLocation) ?
        program_name(fromLocation) : "";
    int allowed = tideSchedule->allowsEntryAt(program_name(this_object()),
        source, time());

    if (!allowed && objectp(user))
    {
        tell_object(user, "High water covers the outfall room. Turn back "
            "west and wait for the water to fall; the Outfall Gate "
            "remains barred.\n");
    }

    return allowed;
}
