//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/summoningResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Call Wolf Companion");
    addSpecification("source", "druid");

    addSpecification("description", "This skill provides the druid with the "
        "knowledge of how to call forth a wolf companion from the wilds. "
        "The wolf is bound to the druid through a primal pact, growing "
        "in strength and ferocity as the druid deepens their connection "
        "to the natural world.");

    addSpecification("number to summon", 1);
    addSpecification("maximum that can be summoned", 1);
    addSpecification("persona", "wolf");
    addSpecification("persona level", 5);

    addSpecification("modifiers", ([
        "/guilds/druid/companions/wolf/ferocity-i.c":({
            (["modifier": "bonus attack",
               "value": 4 ]),
            (["modifier": "bonus damage",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/resilience-i.c":({
            (["modifier": "bonus hit points",
               "value": 75 ]),
        }),
        "/guilds/druid/companions/wolf/agility-i.c":({
            (["modifier": "bonus dodge",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/pack-instinct-i.c":({
            (["modifier": "bonus parry",
               "value": 3 ]),
            (["modifier": "bonus defense",
               "value": 4 ]),
        }),
        "/guilds/druid/companions/wolf/thick-hide-i.c":({
            (["modifier": "bonus soak",
               "value": 1 ]),
            (["modifier": "bonus no armor",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/keen-nose.c":({
            (["modifier": "apply research",
               "value":
                "/guilds/druid/companions/wolf/rending-bite-spell.c" ]),
        }),
        "/guilds/druid/companions/wolf/ferocity-ii.c":({
            (["modifier": "bonus attack",
               "value": 4 ]),
            (["modifier": "bonus damage",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/resilience-ii.c":({
            (["modifier": "bonus hit points",
               "value": 100 ]),
            (["modifier": "bonus constitution",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/agility-ii.c":({
            (["modifier": "bonus dodge",
               "value": 4 ]),
            (["modifier": "bonus dexterity",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/pack-instinct-ii.c":({
            (["modifier": "bonus parry",
               "value": 4 ]),
            (["modifier": "bonus defense",
               "value": 5 ]),
        }),
        "/guilds/druid/companions/wolf/thick-hide-ii.c":({
            (["modifier": "bonus soak",
               "value": 2 ]),
            (["modifier": "bonus no armor",
               "value": 4 ]),
        }),
        "/guilds/druid/companions/wolf/savage-bite.c":({
            (["modifier": "bonus damage",
               "value": 3 ]),
            (["modifier": "bonus strength",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/ferocity-iii.c":({
            (["modifier": "bonus attack",
               "value": 5 ]),
            (["modifier": "bonus damage",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/resilience-iii.c":({
            (["modifier": "bonus hit points",
               "value": 125 ]),
            (["modifier": "bonus constitution",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/agility-iii.c":({
            (["modifier": "bonus dodge",
               "value": 4 ]),
            (["modifier": "bonus dexterity",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/pack-instinct-iii.c":({
            (["modifier": "bonus parry",
               "value": 5 ]),
            (["modifier": "bonus defense",
               "value": 6 ]),
        }),
        "/guilds/druid/companions/wolf/thick-hide-iii.c":({
            (["modifier": "bonus soak",
               "value": 2 ]),
            (["modifier": "bonus no armor",
               "value": 4 ]),
            (["modifier": "bonus constitution",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/primal-vigor.c":({
            (["modifier": "apply research",
               "value":
                "/guilds/druid/companions/wolf/pounce-spell.c" ]),
        }),
        "/guilds/druid/companions/wolf/alpha-presence.c":({
            (["modifier": "bonus attack",
               "value": 5 ]),
            (["modifier": "bonus strength",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/predators-endurance.c":({
            (["modifier": "bonus hit points",
               "value": 150 ]),
            (["modifier": "bonus heal hit points rate",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/lightning-reflexes.c":({
            (["modifier": "bonus dodge",
               "value": 5 ]),
            (["modifier": "bonus parry",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/iron-jaw.c":({
            (["modifier": "bonus damage",
               "value": 4 ]),
            (["modifier": "bonus attack",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/pack-instinct-iv.c":({
            (["modifier": "bonus defense",
               "value": 8 ]),
            (["modifier": "bonus soak",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/natures-fury.c":({
            (["modifier": "apply research",
               "value":
                "/guilds/druid/companions/wolf/hamstring-spell.c" ]),
        }),
        "/guilds/druid/companions/wolf/ferocity-iv.c":({
            (["modifier": "bonus attack",
               "value": 5 ]),
            (["modifier": "bonus damage",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/resilience-iv.c":({
            (["modifier": "bonus hit points",
               "value": 150 ]),
            (["modifier": "bonus heal hit points rate",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/agility-iv.c":({
            (["modifier": "bonus dodge",
               "value": 5 ]),
            (["modifier": "bonus dexterity",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/thick-hide-iv.c":({
            (["modifier": "bonus soak",
               "value": 3 ]),
            (["modifier": "bonus no armor",
               "value": 5 ]),
        }),
        "/guilds/druid/companions/wolf/undying-loyalty.c":({
            (["modifier": "bonus hit points",
               "value": 175 ]),
            (["modifier": "bonus heal hit points",
               "value": 5 ]),
        }),
        "/guilds/druid/companions/wolf/ferocity-v.c":({
            (["modifier": "bonus attack",
               "value": 6 ]),
            (["modifier": "bonus damage",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/agility-v.c":({
            (["modifier": "bonus dodge",
               "value": 5 ]),
            (["modifier": "bonus dexterity",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/savage-howl.c":({
            (["modifier": "apply research",
               "value":
                "/guilds/druid/companions/wolf/savage-mauling-spell.c" ]),
        }),
        "/guilds/druid/companions/wolf/pack-instinct-v.c":({
            (["modifier": "bonus defense",
               "value": 8 ]),
            (["modifier": "bonus soak",
               "value": 3 ]),
            (["modifier": "bonus no armor",
               "value": 5 ]),
        }),
        "/guilds/druid/companions/wolf/primal-resilience.c":({
            (["modifier": "bonus hit points",
               "value": 175 ]),
            (["modifier": "bonus heal hit points",
               "value": 5 ]),
            (["modifier": "bonus heal hit points rate",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/ferocity-vi.c":({
            (["modifier": "bonus attack",
               "value": 6 ]),
            (["modifier": "bonus damage",
               "value": 4 ]),
            (["modifier": "bonus strength",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/resilience-v.c":({
            (["modifier": "bonus hit points",
               "value": 200 ]),
            (["modifier": "bonus constitution",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/thick-hide-v.c":({
            (["modifier": "bonus soak",
               "value": 3 ]),
            (["modifier": "bonus no armor",
               "value": 5 ]),
            (["modifier": "bonus defense",
               "value": 6 ]),
        }),
        "/guilds/druid/companions/wolf/apex-predator.c":({
            (["modifier": "bonus attack",
               "value": 6 ]),
            (["modifier": "bonus damage",
               "value": 4 ]),
            (["modifier": "bonus strength",
               "value": 2 ]),
            (["modifier": "bonus dexterity",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/predatory-instinct.c":({
            (["modifier": "bonus attack",
               "value": 5 ]),
            (["modifier": "bonus damage",
               "value": 3 ]),
        }),
        "/guilds/druid/companions/wolf/indomitable-will.c":({
            (["modifier": "bonus hit points",
               "value": 200 ]),
            (["modifier": "bonus defense",
               "value": 6 ]),
        }),
        "/guilds/druid/companions/wolf/primal-fury.c":({
            (["modifier": "bonus attack",
               "value": 6 ]),
            (["modifier": "bonus damage",
               "value": 4 ]),
        }),
        "/guilds/druid/companions/wolf/spirit-ward.c":({
            (["modifier": "bonus soak",
               "value": 4 ]),
            (["modifier": "bonus defense",
               "value": 8 ]),
        }),
        "/guilds/druid/companions/wolf/relentless-hunter.c":({
            (["modifier": "apply research",
               "value":
                "/guilds/druid/companions/wolf/primal-onslaught-spell.c" ]),
        }),
        "/guilds/druid/companions/wolf/wrath-of-the-pack.c":({
            (["modifier": "bonus attack",
               "value": 8 ]),
            (["modifier": "bonus damage",
               "value": 4 ]),
            (["modifier": "bonus strength",
               "value": 2 ]),
        }),
        "/guilds/druid/companions/wolf/eternal-guardian.c":({
            (["modifier": "bonus hit points",
               "value": 250 ]),
            (["modifier": "bonus heal hit points",
               "value": 8 ]),
            (["modifier": "bonus heal hit points rate",
               "value": 5 ]),
        }),
        "/guilds/druid/companions/wolf/spirit-of-the-wild.c":({
            (["modifier": "bonus hit points",
               "value": 250 ]),
            (["modifier": "bonus attack",
               "value": 8 ]),
            (["modifier": "bonus damage",
               "value": 5 ]),
            (["modifier": "bonus defense",
               "value": 8 ]),
            (["modifier": "bonus soak",
               "value": 4 ]),
        }),
    ]));

    addSpecification("scope", "self");
    addSpecification("research type", "tree root");

    addSpecification("spell point cost", 75);
    addSpecification("stamina point cost", 50);

    addSpecification("event handler", "wolfCompanionEvent");
    addSpecification("command template", "call wolf");
    addSpecification("use composite message", "##InitiatorName## "
        "##Infinitive::let## out a low, resonant howl. After a moment, "
        "a wolf emerges from the shadows, its eyes gleaming with primal "
        "intelligence as it takes its place at ##InitiatorName##'s side.");
}
