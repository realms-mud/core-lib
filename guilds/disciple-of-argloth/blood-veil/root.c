//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/sustainedResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Blood Veil");
    addSpecification("source", "Disciple of Argloth");
    addSpecification("description", "This research provides the Disciple with "
        "the knowledge to weave their own lifeblood into a shroud of dark "
        "energy, forming a corrupted magical barrier that feeds on pain and "
        "amplifies resistance through sacrifice.");

    addSpecification("scope", "self");
    addSpecification("research type", "tree root");
    addSpecification("cooldown", 4);
    addSpecification("hit point cost", 30);
    addSpecification("command template", "blood veil");
    addSpecification("use ability activate message",
        "##InitiatorName## draw##InitiatorReflexive## blood across "
        "##InitiatorPossessive## skin, and a shimmering veil of dark energy "
        "rises around ##InitiatorObjective##.");
    addSpecification("use ability deactivate message",
        "The blood veil around ##InitiatorName## dissipates.");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/blood-veil/tainted-vigil.c",
            "name": "Tainted Vigil",
            "formula": "additive",
            "base value": 2,
            "rate": 1.0
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/blood-veil/argloths-ward.c",
            "name": "Argloth's Ward",
            "formula": "additive",
            "base value": 2,
            "rate": 1.0
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/blood-veil/veil-of-mirost.c",
            "name": "Veil of Mirost",
            "formula": "additive",
            "base value": 2,
            "rate": 1.0
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/disciple-of-argloth/blood-veil/the-last-covenant.c",
            "name": "The Last Covenant",
            "formula": "additive",
            "base value": 5,
            "rate": 1.0
        ]),
        ([
            "type": "skill",
            "name": "blood",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));

    addSpecification("bonus resist undead", 2);
    addSpecification("bonus resist magical", 2);
    addSpecification("bonus resist cold", 1);
    addSpecification("bonus resist acid", 1);
    addSpecification("bonus resist energy", 1);
    addSpecification("bonus resist fire", 1);
    addSpecification("bonus resist electricity", 1);
    addSpecification("bonus resist physical", 1);
    addSpecification("bonus soak", 2);
}
