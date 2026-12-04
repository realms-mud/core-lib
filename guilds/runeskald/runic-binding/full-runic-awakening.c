//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Full Runic Awakening");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald ignites every bound rune "
        "at once in a transcendent surge of power. For a brief duration, "
        "all stats are dramatically enhanced and attacks deal runic damage "
        "in addition to normal weapon damage.");

    addPrerequisite("/guilds/runeskald/runic-binding/rune-body-convergence.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/runic-binding/rune-burst.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke full runic awakening");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::blaze## with blazing rune-light as every inscription ignites at once.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 30);

    addSpecification("bonus attack", 8);
    addSpecification("bonus damage", 10);
    addSpecification("bonus armor class", 6);
    addSpecification("bonus soak", 6);
    addSpecification("bonus hit points", 50);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.07
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.07
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
