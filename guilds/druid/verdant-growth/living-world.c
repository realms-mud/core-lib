//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Living World");
    addSpecification("source", "druid");
    addSpecification("description", "This research transforms the druid into a living world - carrying the verdant realm within.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 69
        ]));

    addPrerequisite("/guilds/druid/verdant-growth/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/verdant-growth/verdant-apotheosis.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus wisdom", 4);
    addSpecification("bonus strength", 2);
    addSpecification("bonus hit points", 50);
    addSpecification("bonus spell points", 150);
    addSpecification("bonus defense", 2);
}
