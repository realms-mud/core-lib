//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Living Stone");
    addSpecification("source", "druid");
    addSpecification("description", "This research gradually transforms the druid's flesh toward the permanence of living stone.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 57
        ]));

    addPrerequisite("/guilds/druid/ancient-ward/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/ancient-ward/fortress-of-nature.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 4);
    addSpecification("bonus soak", 3);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus hit points", 50);
}
