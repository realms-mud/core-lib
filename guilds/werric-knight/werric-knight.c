//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/guilds/baseGuild.c";

/////////////////////////////////////////////////////////////////////////////
public void SetupGuild()
{
    guildName("Werric Knight");
    guildClass("combat");
    addPreferredSkillType("combat");

    prohibitedGuildCombinations(({ "Scion of Dhuras", "fighter", "monk", "Aegis Guard",
        "Drambor Edlothiad", "Guardian of Khazurath", "Wrathguard",
        "Disciple of Argloth", "Hand of Bilanx", "League of Assassins",
        "ranger", "rogue" }));

    addRank("initiate", ([
        "name": "initiate",
        "title": "the Werric Knight",
        "pretitle": "Initiate",
        "next rank": "sworn knight",
        "delay for next promotion": 1200
    ]));

    addRank("sworn knight", ([
        "name": "sworn knight",
        "title": "the Werric Knight",
        "pretitle": "Sworn Knight",
        "previous rank": "initiate",
        "next rank": "knight commander",
        "delay for next promotion": 3600
    ]));

    addRank("knight commander", ([
        "name": "knight commander",
        "title": "the Werric Knight",
        "pretitle": "Knight Commander",
        "previous rank": "sworn knight",
        "next rank": "lord marshal",
        "delay for next promotion": 7200
    ]));

    addRank("lord marshal", ([
        "name": "lord marshal",
        "title": ", Lord Marshal of Werric",
        "pretitle": "Lord Marshal",
        "previous rank": "knight commander"
    ]));

    setDefaultRank("initiate");

    addCriteria("hit points", ([
        "type": "modifier",
        "apply": "5 every level",
        "begin at level": 1
    ]));

    addCriteria("spell points", ([
        "type": "modifier",
        "apply": "2 every level",
        "begin at level": 1
    ]));

    addCriteria("stamina points", ([
        "type": "modifier",
        "apply": "3 every level",
        "begin at level": 1
    ]));

    addCriteria("weapon attack", ([
        "type": "attack",
        "apply": "1 every 5 levels"
    ]));

    addCriteria("attribute points", ([
        "type": "attribute points",
        "apply": "1 every 5 levels"
    ]));

    addCriteria("skill points", ([
        "type": "skill points",
        "apply": "5 every level"
    ]));

    addCriteria("initial research points", ([
        "type": "research points",
        "apply": "5 at level 1"
    ]));

    addCriteria("research points", ([
        "type": "research points",
        "apply": "1 every level"
    ]));

    addCriteria("supplemental research points", ([
        "type": "research points",
        "apply": "2 every 5 levels"
    ]));

    addCriteria("sword mastery", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/werric-knight/sword-mastery.c"
    ]));

    addCriteria("shield of hillgarath", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/werric-knight/shield-mastery.c"
    ]));

    addCriteria("oath-bound", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/werric-knight/oath-bound.c"
    ]));

    addCriteria("light magic", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/werric-knight/light-magic.c"
    ]));

    addCriteria("defensive tactics", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/werric-knight/defensive-tactics.c"
    ]));

    addCriteria("discipline", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/werric-knight/discipline.c"
    ]));

    addCriteria("unbroken will", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/werric-knight/unbroken-will.c"
    ]));

    addCriteria("elven martial arts", ([
        "type": "research tree",
        "apply": "at level 3",
        "research tree": "/guilds/werric-knight/elven-martial-arts.c"
    ]));

    addCriteria("mounted combat", ([
        "type": "research tree",
        "apply": "at level 3",
        "research tree": "/guilds/werric-knight/mounted-combat.c"
    ]));

    addCriteria("tactical warfare", ([
        "type": "research tree",
        "apply": "at level 5",
        "research tree": "/guilds/werric-knight/tactical-warfare.c"
    ]));

    addCriteria("knightly virtues", ([
        "type": "research tree",
        "apply": "at level 5",
        "research tree": "/guilds/werric-knight/knightly-virtues.c"
    ]));

    addCriteria("defender of the crown", ([
        "type": "research tree",
        "apply": "at rank knight commander",
        "research tree": "/guilds/werric-knight/defender-of-crown.c"
    ]));

    addCriteria("lord marshal's command", ([
        "type": "research tree",
        "apply": "at rank lord marshal",
        "research tree": "/guilds/werric-knight/lord-marshal.c"
    ]));
}
