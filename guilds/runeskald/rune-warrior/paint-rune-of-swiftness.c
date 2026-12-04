//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Swiftness");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints a rune of "
        "swiftness across their arms and legs, increasing their "
        "dodge and overall defensive speed.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 4]));
    addPrerequisite("/guilds/runeskald/rune-warrior/body-rune-mastery.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke paint rune of swiftness");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::paint## flowing runes of swiftness along their limbs.");

    addSpecification("spell point cost", 22);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus dodge", 3);
    addSpecification("bonus dexterity", 2);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "dexterity",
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
