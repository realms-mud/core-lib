//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Consume Essence");
    addSpecification("source", "Disciple of Argloth");
    addSpecification("description", "This research teaches the Disciple to consume the very essence of a target, annihilating their life force and absorbing it entirely.");

    addPrerequisite(
        "/guilds/disciple-of-argloth/necromancy/death-shroud.c",
        (["type": "research"]));
    addPrerequisite("level",
        (["type": "level",
          "guild": "Disciple of Argloth",
          "value": 66
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 260);
    addSpecification("hit point cost", 60);
    addSpecification("damage hit points", ({
        ([
            "probability": 70,
            "base damage": 55,
            "range": 90
        ]),
        ([
            "probability": 30,
            "base damage": 110,
            "range": 180
        ]),
    }));
    addSpecification("damage type", "magical");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/necromancy/bone-mastery.c",
            "name": "Bone Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.15
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/necromancy/necromantic-surge.c",
            "name": "Necromantic Surge",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/necromancy/plague-bearer.c",
            "name": "Plague Bearer",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/necromancy/undead-fortitude.c",
            "name": "Undead Fortitude",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/necromancy/necrotic-amplification.c",
            "name": "Necrotic Amplification",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "skill",
            "name": "body",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "skill",
            "name": "magical essence",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "spirit",
            "formula": "additive",
            "rate": 0.05
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.50
        ]),
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.25
        ]),
        ([
            "type": "level",
            "name": "Disciple of Argloth",
            "formula": "additive",
            "rate": 0.50
        ])
    }));

    addSpecification("cooldown", 70);
    addSpecification("command template", "consume essence [at ##Target##]");
    addSpecification("use ability message", "##InitiatorName## consume##InitiatorReflexive## the essence of ##TargetName##, absorbing their life force entirely.");
    addSpecification("siphon hit points", ({
        ([
            "probability": 100,
            "base damage": 30,
            "range": 50
        ])
    }));
    addSpecification("siphon spell points", ({
        ([
            "probability": 100,
            "base damage": 20,
            "range": 30
        ])
    }));
}
