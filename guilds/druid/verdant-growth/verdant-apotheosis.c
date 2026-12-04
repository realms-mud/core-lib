//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Verdant Apotheosis");
    addSpecification("source", "druid");
    addSpecification("description", "This research marks the druid's apotheosis into a being of pure verdant life force.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 67
        ]));

    addPrerequisite("/guilds/druid/verdant-growth/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/verdant-growth/world-tree-form.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus constitution", 3);
    addSpecification("bonus wisdom", 3);
    addSpecification("bonus strength", 2);
    addSpecification("bonus hit points", 75);
    addSpecification("bonus spell points", 125);
}
