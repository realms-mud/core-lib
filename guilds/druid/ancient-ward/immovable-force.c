//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Immovable Force");
    addSpecification("source", "druid");
    addSpecification("description", "This research marks the druid as an immovable force of nature - nearly impossible to harm.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 63
        ]));

    addPrerequisite("/guilds/druid/ancient-ward/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/ancient-ward/living-stone.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 4);
    addSpecification("bonus soak", 4);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus wisdom", 2);
    addSpecification("bonus hit points", 50);
}
