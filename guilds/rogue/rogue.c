//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/guilds/baseGuild.c";

/////////////////////////////////////////////////////////////////////////////
public void SetupGuild()
{
    guildName("rogue");
    guildClass("combat");
    addPreferredSkillType("combat");
    addPreferredSkillType("subterfuge");

    prohibitedGuildCombinations(({ "Scion of Dhuras", "monk" }));

    addCriteria("hit points", ([
        "type": "modifier",
        "apply" : "4 every level",
        "begin at level" : 1
    ]));

    addCriteria("spell points", ([
        "type": "modifier",
        "apply" : "2 every level",
        "begin at level" : 1
    ]));

    addCriteria("stamina points", ([
        "type": "modifier",
        "apply" : "4 every level",
        "begin at level" : 1
    ]));

    addCriteria("weapon attack", ([
        "type": "attack",
        "apply" : "1 every 15 levels"
    ]));

    addCriteria("attribute points", ([
        "type": "attribute points",
        "apply": "1 every 5 levels"
    ]));

    addCriteria("skill points", ([
        "type": "skill points",
        "apply" : "5 every level"
    ]));

    addCriteria("research points", ([
        "type": "research points",
        "apply": "1 every level"
    ]));

    addCriteria("supplemental research points", ([
        "type": "research points",
        "apply": "2 every 5 levels"
    ]));

    addCriteria("shadow arts", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/rogue/shadow-arts.c"
    ]));

    addCriteria("blade craft", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/rogue/blade-craft.c"
    ]));

    addCriteria("dirty fighting", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/rogue/dirty-fighting.c"
    ]));

    addCriteria("acrobatics", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/rogue/acrobatics.c"
    ]));

    addCriteria("subterfuge", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/rogue/subterfuge.c"
    ]));

    addCriteria("thievery", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/rogue/thievery.c"
    ]));

    addCriteria("poison lore", ([
        "type": "research tree",
        "apply": "at level 3",
        "research tree": "/guilds/rogue/poison-lore.c"
    ]));

    addCriteria("opportunism", ([
        "type": "research tree",
        "apply": "at level 3",
        "research tree": "/guilds/rogue/opportunism.c"
    ]));
}
