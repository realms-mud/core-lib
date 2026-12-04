//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "One With Nature");
    addSpecification("source", "druid");
    addSpecification("description", "This research represents the pinnacle of the druid's physical and spiritual union with the natural world.");

    addPrerequisite("/guilds/druid/verdant-growth/root.c",
        ([ "type": "research" ]));

    addPrerequisite("level", ([
        "type": "level",
        "guild": "druid",
        "value": 43
    ]));

    addPrerequisite("/guilds/druid/verdant-growth/body-of-the-wild.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus constitution", 1);
    addSpecification("bonus wisdom", 2);
    addSpecification("bonus hit points", 50);
    addSpecification("bonus spell points", 150);
    addSpecification("bonus heal hit points rate", 3);
    addSpecification("bonus heal spell points rate", 3);
}
