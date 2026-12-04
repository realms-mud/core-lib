//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Leviathan's Power");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the ability to channel the leviathan's might.");

    addPrerequisite("/guilds/ranger/natures-ally/tigers-ferocity.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 57
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 10);
    addSpecification("stamina point cost", 75);
    addSpecification("command template", "leviathans power");
    addSpecification("bonus damage", 6);
    addSpecification("bonus attack", 6);

    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::channels## "
        "the power of the leviathan.");
}
