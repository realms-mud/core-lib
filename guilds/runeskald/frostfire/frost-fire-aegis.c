//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Frost-Fire Aegis");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald wraps themselves in a "
        "swirling aegis of both frost and fire that reflects elemental "
        "damage back at attackers and grants broad resistance bonuses.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 14]));
    addPrerequisite("/guilds/runeskald/frostfire/frostfire-aura.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/frostfire/frostfire-mastery.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke frost-fire aegis");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::raise## a swirling aegis of frost and fire that crackles around them.");

    addSpecification("spell point cost", 45);
    addSpecification("stamina point cost", 18);

    addSpecification("bonus resist cold", 8);
    addSpecification("bonus resist fire", 8);
    addSpecification("bonus damage reflection", 5);
    addSpecification("bonus armor class", 4);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.09
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
