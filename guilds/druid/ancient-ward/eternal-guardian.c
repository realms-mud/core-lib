//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
//                      See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Eternal Guardian");
    addSpecification("source", "druid");
    addSpecification("description", "This research elevates the druid to the status of an eternal guardian of the natural realm.");

    addPrerequisite("/guilds/druid/ancient-ward/root.c",
        ([ "type": "research" ]));
    addPrerequisite("level", ([
        "type": "level", "guild": "druid", "value": 49
    ]));

    addPrerequisite("/guilds/druid/ancient-ward/primal-ward.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 6);
    addSpecification("bonus soak", 5);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus wisdom", 2);
    addSpecification("bonus hit points", 50);
}
