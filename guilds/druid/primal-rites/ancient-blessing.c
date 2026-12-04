//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedRitualResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancient Blessing");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid "
        "knowledge of the ancient blessing - a rite invoking the "
        "combined blessings of the ancient druids using rare wormwood "
        "and borage.");

    addPrerequisite("/guilds/druid/primal-rites/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/primal-rites/greater-hunt.c",
        ([ "type": "research" ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 33
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("consumables", ([
        "wormwood": 1,
        "borage": 1,
    ]));

    addSpecification("duration", 500);
    addSpecification("bonus defense", 5);
    addSpecification("bonus attack", 6);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus wisdom", 2);

    addSpecification("cooldown", 240);
    addSpecification("command template", "ancient blessing");
    addSpecification("use ability message", "##InitiatorName## "
        "##Infinitive::call## upon the spirit-druids of old, their "
        "ancient power ##Infinitive::manifest## as a tangible "
        "blessing.");
    addSpecification("use ability fail message", "##InitiatorName## "
        "##Infinitive::lack## the required wormwood and borage for "
        "the ancient blessing.");
}
