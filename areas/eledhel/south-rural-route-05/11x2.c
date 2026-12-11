//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public int investigate(string subject)
{
    int handled = 0;
    if (stringp(subject) && lower_case(subject) == "orchard drain marks")
    {
        handled = 1;
        tell_object(this_player(), "The drain is choked with a freshly "
            "broken pear limb and leaf-mould. The split wood is ragged, "
            "with no blade marks; water has backed up against the bridge "
            "stones rather than being deliberately diverted. The ditch "
            "rota names Rilwen's orchard hands for spring clearing; ask "
            "her in Tirwen before changing the flow.\n");
    }
    return handled;
}

/////////////////////////////////////////////////////////////////////////////
public void init()
{
    environment::init();
    add_action("investigate", "investigate");
}

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "south");

    addExit("west", "/areas/eledhel/south-rural-route-05/10x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-05/12x2.c");
}
