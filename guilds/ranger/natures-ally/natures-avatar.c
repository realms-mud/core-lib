//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Nature's Avatar");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the ability to channel all of nature's fury.");

    addPrerequisite("/guilds/ranger/natures-ally/griffons-valor.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 65
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 10);
    addSpecification("stamina point cost", 100);
    addSpecification("command template", "natures avatar");
    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 6);

    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::becomes## "
        "an avatar of nature's fury.");
}
