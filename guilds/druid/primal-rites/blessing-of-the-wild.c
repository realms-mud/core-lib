//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedRitualResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Blessing of the Wild");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid "
        "knowledge of the blessing of the wild - the ultimate blessing "
        "rite, consuming clary-sage and mugwort to invoke the full "
        "favor of primal wilderness.");

    addPrerequisite("/guilds/druid/primal-rites/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/primal-rites/ancient-blessing.c",
        ([ "type": "research" ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 45
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("consumables", ([
        "clary-sage": 1,
        "mugwort": 1,
    ]));

    addSpecification("duration", 600);
    addSpecification("bonus defense", 5);
    addSpecification("bonus attack", 5);
    addSpecification("bonus dodge", 2);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus wisdom", 2);
    addSpecification("bonus strength", 2);

    addSpecification("cooldown", 300);
    addSpecification("command template", "blessing of the wild");
    addSpecification("use ability message", "##InitiatorName## "
        "##Infinitive::raise## ##InitiatorPossessive## arms to the "
        "wild sky and ##Infinitive::invoke## the blessing of every "
        "creature, forest, and storm - the full favor of nature "
        "##Infinitive::settle## upon ##InitiatorObjective## like "
        "a mantle of living power.");
    addSpecification("use ability fail message", "##InitiatorName## "
        "##Infinitive::lack## the required clary-sage and mugwort "
        "for the blessing of the wild.");
}
