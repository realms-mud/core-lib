//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ode of Iron");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings the ode of iron, "
        "hardening their body to physical punishment and granting a "
        "bonus to soak and armor class.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 5]));
    addPrerequisite("/guilds/runeskald/song-of-power/rallying-cry.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing ode of iron");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::sing## the ode of iron, skin hardening with each resonating phrase.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus soak", 4);
    addSpecification("bonus armor class", 3);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "singing",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.05
        ])
    }));
}
