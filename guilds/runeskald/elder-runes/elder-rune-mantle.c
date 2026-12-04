//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Elder Rune Mantle");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald wraps themselves in a "
        "flowing mantle of elder rune energy, gaining bonuses to attack, "
        "damage, and spell point recovery while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 10]));
    addPrerequisite("/guilds/runeskald/elder-runes/rune-of-power.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke elder rune mantle");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::weave## a flowing mantle of elder rune light around themselves.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 14);

    addSpecification("bonus attack", 4);
    addSpecification("bonus damage", 4);
    addSpecification("bonus heal spell points", 3);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "intelligence",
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
