//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ember Weapon");
    addSpecification("source", "disciple of ferianth");
    addSpecification("description", "This research provides the user with the "
        "knowledge of empowering an ally's weapon with sacred embers, "
        "enhancing fire damage and granting additional attacks.");
    addSpecification("usage summary", "Weapon enhancement with fire damage and extra attack");

    addPrerequisite("/guilds/disciple-of-ferianth/ember-arts/fury-of-flames.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Disciple of Ferianth",
            "value": 19
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 65);
    addSpecification("effect", "beneficial");

    addSpecification("bonus fire attack", 25);
    addSpecification("bonus attack", 8);
    addSpecification("bonus weapon attack", 1);
    addSpecification("duration", 180);

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/disciple-of-ferianth/ember-arts/ember-potency.c",
            "name": "Ember Potency",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.15
        ]),
        ([
            "type": "skill",
            "name": "elemental fire",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "level",
            "name": "Disciple of Ferianth",
            "formula": "additive",
            "rate": 0.10
        ])
    }));

    addSpecification("cooldown", 120);
    addSpecification("event handler", "emberWeaponEvent");
    addSpecification("command template", "ember weapon [at ##Target##]");

    addSpecification("use ability message", "##InitiatorName## "
        "##Infinitive::empower## ##TargetName##'s weapon with sacred embers! "
        "The weapon glows with divine fire.");
}
