//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of Wrath");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints a rune of wrath "
        "across their chest, channeling ancestral fury into a sustained "
        "bonus to attack and damage.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 3]));
    addPrerequisite("/guilds/runeskald/rune-warrior/body-rune-mastery.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke paint rune of wrath");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::trace## a blazing rune of wrath across their chest.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus attack", 3);
    addSpecification("bonus damage", 3);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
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
