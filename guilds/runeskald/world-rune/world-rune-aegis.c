//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "World Rune Aegis");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald speaks a world rune of "
        "protection that wraps them in a sustained barrier of primordial "
        "runic force, dramatically increasing soak and armor class.");

    addPrerequisite("/guilds/runeskald/world-rune/rune-of-sundering.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/world-rune/rune-of-binding-flesh.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke world rune aegis");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::speak## a world rune of warding and blazing runic light encases their body.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus soak", 12);
    addSpecification("bonus armor class", 10);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
