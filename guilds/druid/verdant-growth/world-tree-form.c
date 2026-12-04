//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "World Tree Form");
    addSpecification("source", "druid");
    addSpecification("description", "This research transforms the druid toward the form of a world tree - ageless and immovable.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 63
        ]));

    addPrerequisite("/guilds/druid/verdant-growth/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/verdant-growth/verdant-eternal.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus wisdom", 3);
    addSpecification("bonus hit points", 75);
    addSpecification("bonus spell points", 100);
    addSpecification("bonus defense", 1);
}
