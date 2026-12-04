//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rapid Sending");
    addSpecification("source", "oneiromancer");
    addSpecification("description", "This research provides the user with the "
        "knowledge of executing psionic attacks with greatly increased speed, "
        "reducing the recovery time between assaults. It can only be used "
        "as part of a combination attack.");
    addSpecification("usage summary", "A tactical modifier that reduces "
        "cooldown time");

    addPrerequisite("/guilds/oneiromancer/projection-methods/misdirection.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "oneiromancer",
            "value": 23
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 18);

    addSpecification("damage hit points", ({ ([
            "probability": 80,
            "base damage": 18,
            "range": 36
        ]),
        ([
            "probability": 20,
            "base damage": 36,
            "range": 72
        ])
    }));

    addSpecification("damage type", "psionic");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/oneiromancer/projection-methods/refined-conduit.c",
            "name": "Refined Conduit",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.10
        ]),
        ([
            "type": "research",
            "research item": "/guilds/oneiromancer/projection-methods/perfected-conduit.c",
            "name": "Perfected Conduit",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.15
        ]),
        ([
            "type": "skill",
            "name": "mind",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "additive",
            "rate": 0.15
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.25
        ]),
        ([
            "type": "attribute",
            "name": "dexterity",
            "formula": "additive",
            "rate": 0.50
        ])
    }));

    addSpecification("cooldown", 6);
    addSpecification("event handler", "rapidSendingEvent");

    addSpecification("use combination message", "##Infinitive::accelerate## "
        "the psychic assault with blinding speed");
}
