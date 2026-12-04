//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Primal Fury");
    addSpecification("source", "druid");
    addSpecification("description", "This research channels the raw fury of the untamed wild into every destructive spell.");

    addPrerequisite("level", ([
        "type": "level",
        "guild": "druid",
        "value": 17
    ]));

    addPrerequisite("/guilds/druid/natures-wrath/molten-core.c",
        ([ "type": "research" ]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("affected research", ([
        "Thorn Whip": 15,
        "Stone Fist": 15,
        "Wildfire": 15,
        "Eruption": 15,
        "Magma Surge": 15,
        "Scorched Earth": 15,
        "Earthen Grasp": 15,
        "Conflagration": 15,
        "Earthquake": 15,
        "Volcanic Fury": 15,
    ]));
}
