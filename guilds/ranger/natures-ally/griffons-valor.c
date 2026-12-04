//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Griffon's Valor");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the ability to channel the griffon's courage.");

    addPrerequisite("/guilds/ranger/natures-ally/dragons-presence.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 51
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 10);
    addSpecification("stamina point cost", 70);
    addSpecification("command template", "griffons valor");
    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 4);

    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::channels## "
        "the valor of the griffon.");
}
