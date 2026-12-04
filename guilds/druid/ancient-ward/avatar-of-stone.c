//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Avatar of Stone");
    addSpecification("source", "druid");
    addSpecification("description", "This research transforms the druid into a living avatar of ancient stone and root.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 69
        ]));

    addPrerequisite("/guilds/druid/ancient-ward/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/ancient-ward/immovable-force.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 5);
    addSpecification("bonus soak", 4);
    addSpecification("bonus constitution", 4);
    addSpecification("bonus wisdom", 3);
    addSpecification("bonus hit points", 75);
    addSpecification("bonus spell points", 100);
}
