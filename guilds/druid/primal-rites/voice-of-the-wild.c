//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Voice of the Wild");
    addSpecification("source", "druid");
    addSpecification("description", "This research transforms the druid into a living conduit of nature, permanently empowered.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 65
        ]));

    addPrerequisite("/guilds/druid/primal-rites/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/primal-rites/elder-herbalist.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus wisdom", 2);
    addSpecification("bonus constitution", 1);
    addSpecification("bonus spell points", 100);
    addSpecification("bonus hit points", 40);
}
