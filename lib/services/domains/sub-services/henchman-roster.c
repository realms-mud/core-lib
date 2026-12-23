//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";
#include "henchman-names.h"

/////////////////////////////////////////////////////////////////////////////
public nomask int getDomainHenchmanHireCost(string profession,
    string rating)
{
    int ret = 0;
    string *hireableProfessions = ({
        "arcane craftsman", "architect", "armorer", "blacksmith",
        "carpenter", "engineer", "foreman", "forester", "miner",
        "stonemason", "weaponsmith"
    });

    if (member(hireableProfessions, profession) > -1)
    {
        if (rating == "apprentice")
        {
            ret = 250;
        }
        else if (rating == "journeyman")
        {
            ret = 1000;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isValidActivity(string location, string activity)
{
    return 1;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string canonicalHenchmanType(string type)
{
    string ret = type;
    if (stringp(type) &&
        member(({ "senechal", "seneschal" }), lower_case(type)) > -1)
    {
        ret = "seneschal";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isValidHenchmanType(string data)
{
    string canonicalType = canonicalHenchmanType(data);
    return member(({ "aegis", "diplomat", "seneschal", "advisor", "soldier",
        "concubine", "magic user", "artisan", "sage", "noble", "scholar", 
        "scion of dhuras", "phaedra", "engineer", "architect", "blacksmith", 
        "carpenter", "stonemason", "armorer", "weaponsmith", "banker",
        "innkeeper",
        "foreman", "forester", "retailer", "administrator", "scientist",
        "farmer",
        "arcane craftsman", "miner", "trader", "priest", "monk", "druid",
        "entertainer", "sailor", "marine", "navigator", "quartermaster" }),
        canonicalType) > -1;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isValidHenchman(mapping data)
{
    int ret = mappingp(data);
    if (ret && member(data, "skills"))
    {
        ret &&= mappingp(data["skills"]) && sizeof(data["skills"]);
        if (ret)
        {
            object skillsService = 
                getService("skills");

            foreach(string skill in m_indices(data["skills"]))
            {
                ret &&= skillsService->isValidSkill(skill);
            }
        }
    }

    if (ret && member(data, "traits"))
    {
        ret &&= pointerp(data["traits"]) && sizeof(data["traits"]);
        if (ret)
        {
            object traitsService = 
                getService("traits");

            foreach(string trait in data["traits"])
            {
                ret &&= traitsService->validTrait(trait);
            }
        }
    }

    return ret && mappingp(data) && member(data, "name") &&
        member(data, "type") && isValidHenchmanType(data["type"]) &&
        member(data, "persona") && member(data, "level") &&
        member(data, "activity");
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getHenchmanFromData(mapping data, object user)
{
    object ret = 0;
    
    if (isValidHenchman(data))
    {
        ret = clone_object("/lib/realizations/henchman.c");
        ret->setHenchmanData(data, user);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getHenchmanDisplayName(object henchman)
{
    string ret = "";

    if (objectp(henchman))
    {
        ret = henchman->Name();
        string title = henchman->Title();
        if (stringp(title) && sizeof(title))
        {
            ret += " " + title;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getName(string gender)
{
    return (gender == "female") ? femaleNames[random(sizeof(femaleNames))] :
        maleNames[random(sizeof(maleNames))];
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getFamilyName()
{
    return familyNames[random(sizeof(familyNames))];
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getRandomHenchman(string type, string rating, int cost,
    int duration)
{
    mapping ret = ([]);
    string canonicalType = canonicalHenchmanType(type);

    if(isValidHenchmanType(type) &&
       (member(({ "apprentice", "journeyman", "master" }), rating) > -1))
    {
        string gender = (random(100) >= 50) ? "female": "male";

        ret = ([
            "name": getName(gender),
            "house": getFamilyName(),
            "gender": gender,
            "type": canonicalType,
            "traits": ({ sprintf("/lib/instances/traits/domains/%s-%s.c",
                rating, regreplace(canonicalType, " ", "-", 1)) }),
            "cost": cost,
            "duration": duration,
            "persona": "swordsman",
            "level": 5,
            "activity": "idle"
        ]);
    }

    return ret;
}

