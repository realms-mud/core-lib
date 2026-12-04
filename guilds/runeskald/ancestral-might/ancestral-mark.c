//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestral Mark");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald places an ancestral mark "
        "on a foe, making them easier to strike and weaker to spiritual "
        "attacks for a time.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 4]));
    addPrerequisite("/guilds/runeskald/ancestral-might/spirit-bolt.c",
        (["type": "research"]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestral mark ##Target##");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::brand## ##TargetName## with a glowing ancestral mark.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 8);

    addSpecification("penalty to attack", 2);
    addSpecification("penalty to defense", 2);
    addSpecification("duration", 15);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.05
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
