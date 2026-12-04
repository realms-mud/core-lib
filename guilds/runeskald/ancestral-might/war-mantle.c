//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestor's War Mantle");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald drapes themselves in the "
        "spiritual war mantle of a legendary ancestor, greatly enhancing "
        "attack, damage, and defense while it holds.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 13]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestral-wrath.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/song-of-power/elder-saga.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke war mantle");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::don## the war mantle of their greatest ancestor, radiant with ancient power.");

    addSpecification("spell point cost", 60);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 6);
    addSpecification("bonus armor class", 6);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.06
        ]),
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.06
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/ancestral-might/ancestral-blessing.c",
            "name": "Ancestral Blessing",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
