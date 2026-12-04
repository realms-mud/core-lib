//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedRitualResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rite of Warding");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid "
        "knowledge of the rite of warding - a protective ritual "
        "performed with rosemary that invokes a lasting ward of "
        "natural protection.");

    addPrerequisite("/guilds/druid/primal-rites/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/primal-rites/rite-of-mending.c",
        ([ "type": "research" ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 5
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("consumables", ([
        "rosemary": 1,
    ]));

    addSpecification("duration", 300);
    addSpecification("bonus defense", 2);
    addSpecification("bonus soak", 1);

    addSpecification("cooldown", 120);
    addSpecification("command template", "rite of warding");
    addSpecification("use ability message", "##InitiatorName## "
        "##Infinitive::crush## rosemary and ##Infinitive::trace## "
        "warding sigils in the air, a protective aura "
        "##Infinitive::settle## about ##InitiatorObjective##.");
    addSpecification("use ability fail message", "##InitiatorName## "
        "##Infinitive::reach## for rosemary but ##Infinitive::find## "
        "none - the rite of warding requires rosemary.");
}
