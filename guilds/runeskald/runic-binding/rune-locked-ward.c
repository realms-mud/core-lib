//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune-Locked Ward");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald triggers the latent power "
        "within their warding rune, raising a short-lived runic barrier "
        "that absorbs incoming damage.");

    addPrerequisite("/guilds/runeskald/runic-binding/runic-flesh.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke rune-locked ward");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::flare## the warding rune, wreathed in a barrier of runic light.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus soak", 10);
    addSpecification("bonus armor class", 5);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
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
