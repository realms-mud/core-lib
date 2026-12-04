//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Runic War Form");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald channels all body and "
        "weapon runes simultaneously into a supreme war form, granting "
        "exceptional bonuses to all combat attributes.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 20]));
    addPrerequisite("/guilds/runeskald/rune-warrior/runic-rampage.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/rune-warrior/runic-devastation.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke runic war form");
    addSpecification("use ability message",
        "##InitiatorName##'s runes blaze with combined power as they enter the supreme runic war form.");

    addSpecification("spell point cost", 50);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus attack", 7);
    addSpecification("bonus damage", 7);
    addSpecification("bonus armor class", 6);
    addSpecification("bonus soak", 4);
    addSpecification("bonus heal hit points", 4);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.10
        ]),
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
