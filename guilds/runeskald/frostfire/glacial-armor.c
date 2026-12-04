//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Glacial Armor");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sheathes themselves in "
        "a layer of rune-ice, gaining a defensive bonus and cold resistance "
        "while it persists.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 4]));
    addPrerequisite("/guilds/runeskald/frostfire/frost-bolt.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "glacial armor");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::encase## themselves in a crackling shell of rune-ice.");

    addSpecification("spell point cost", 22);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus armor class", 4);
    addSpecification("bonus resist cold", 5);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.05
        ])
    }));
}
