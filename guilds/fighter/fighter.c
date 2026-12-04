//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/guilds/baseGuild.c";

/////////////////////////////////////////////////////////////////////////////
public void SetupGuild()
{
    guildName("fighter");
    guildClass("combat");
    addPreferredSkillType("combat");
    prohibitedGuildCombinations(({ "Scion of Dhuras", "Aegis Guard" }));

    addCriteria("hit points", ([
        "type": "modifier",
        "apply" : "6 every level",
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

    string *weaponSkills = ({
        "long sword",
        "hand and a half sword",
        "two-handed sword",
        "dagger",
        "short sword",
        "axe",
        "pole arm",
        "mace",
        "hammer",
        "flail",
        "staff"
    });
    foreach(string skill in weaponSkills)
    {
        addCriteria(skill, ([
            "type": "skill",
            "apply": "1 every 2 levels"
        ]));
    }

    addCriteria("dodge", ([
        "type": "skill",
        "apply": "1 every 2 levels"
    ]));

    addCriteria("parry", ([
        "type": "skill",
        "apply": "1 every 2 levels"
    ]));

    addCriteria("damage", ([
        "type": "modifier",
        "apply": "2 every level"
    ]));

    addCriteria("defense", ([
        "type": "modifier",
        "apply": "2 every 5 levels"
    ]));

    addCriteria("attack", ([
        "type": "modifier",
        "apply": "1 every 2 levels"
    ]));

    addCriteria("attribute points", ([
        "type": "attribute points",
        "apply": "1 every 5 levels"
    ]));

    addCriteria("skill points", ([
        "type": "skill points",
        "apply" : "5 every level"
    ]));

    addCriteria("initial research points", ([
        "type": "research points",
        "apply" : "5 at level 1"
    ]));

    addCriteria("research points", ([
        "type": "research points",
        "apply" : "1 every level"
    ]));

    addCriteria("supplemental research points", ([
        "type": "research points",
        "apply" : "2 every 5 levels"
    ]));

    addCriteria("blade attacks", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/fighter/blade-attacks.c"
    ]));

    addCriteria("axe attacks", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/fighter/axe-attacks.c"
    ]));

    addCriteria("polearm attacks", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/fighter/polearm-attacks.c"
    ]));

    addCriteria("shields", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/fighter/shields.c"
    ]));

    addCriteria("bludgeon attacks", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/fighter/bludgeon-attacks.c"
    ]));

    addCriteria("combat techniques", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/fighter/combat-techniques.c"
    ]));
}
