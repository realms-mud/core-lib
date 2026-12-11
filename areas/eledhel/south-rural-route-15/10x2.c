//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/landforms/mound.c", "north");
    addFeature("/lib/environment/features/water/spring.c", "south");
    addItem("/lib/environment/items/objects/spring-votive-stones.c", "south");
    addNonCombatCreature(({ "farmer" }));
    addExit("west", "/areas/eledhel/south-rural-route-15/9x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-15/11x2.c");
}

/////////////////////////////////////////////////////////////////////////////
public void init()
{
    environment::init();
    add_action("investigateVotiveStones", "investigate");
}

/////////////////////////////////////////////////////////////////////////////
public int investigateVotiveStones(string subject)
{
    int handled = 0;
    if (stringp(subject) &&
        member(({ "votive stones", "spring votive stones", "offerings" }),
            lower_case(subject)) > -1)
    {
        handled = 1;
        tell_object(this_player(), "The tokens are ordinary keepsakes left "
            "by travelers: a child's carved bird, a copper button, and "
            "blue thread. A farmer tending the spring says people leave "
            "them here before the autumn grazing turns, when neighboring "
            "holders agree which slopes may be shared.\n");
    }
    return handled;
}
