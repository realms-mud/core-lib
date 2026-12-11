//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The narrowing channel at the harbor edge");
    addDecorator("ruined interior east-west hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    setEncounterLevel(2);
    addNonCombatCreature(({ "otter", "mink", "rat" }));
    addObject("/areas/eledhel/under-city/southern-drains/characters/"
        "wat.c");

    addExit("west", "/areas/eledhel/under-city/southern-drains/22x7.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/24x7.c");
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
        tell_object(user, "High water covers the next culvert. Turn back "
            "west and wait for the water to fall; the Outfall Gate "
            "remains barred.\n");
    }

    return allowed;
}
