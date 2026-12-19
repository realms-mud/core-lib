//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/core/thing.c";
#include "/lib/modules/secure/materialAttributes.h"

/////////////////////////////////////////////////////////////////////////////
static nomask string *validMaterialAttributes()
{
    return ({ "name", "gender", "aliases", "short", "long", "size", "title",
              "pretitle", "message in", "message out", "message home",
              "message clone", "magical message in", "magical message out",
              "age", "money", "invisibility" });
}

/////////////////////////////////////////////////////////////////////////////
public varargs string Name(string newName)
{
    if(newName && (!name || !function_exists("isPlayer", this_object())))
    {
        name = newName;
    }

    return ghost ? "some mist" : capitalize(name);
}

/////////////////////////////////////////////////////////////////////////////
public nomask string RealName()
{
    return name;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string creationDate()
{
    return whenCreated;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string lastLogin()
{
    return LastLogin;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string savedLocation()
{
    return location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping savedDomainLocation()
{
    mapping ret = 0;
    string *parts = stringp(location) ? explode(location, "|") : ({});
    string *holdingId = sizeof(parts) > 1 ?
        explode(parts[1], ":") : ({});

    if (sizeof(parts) == 4 && parts[0] == "domain-location" &&
        sizeof(holdingId) == 2 && sizeof(holdingId[0]) &&
        sizeof(holdingId[1]) && sizeof(parts[2]) && sizeof(parts[3]))
    {
        ret = ([
            "owner": holdingId[0],
            "holding": holdingId[1],
            "segment": parts[2],
            "fallback": parts[3]
        ]);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolveSavedLocation()
{
    mapping ret = ([]);
    mapping domainLocation = savedDomainLocation();
    object room = 0;
    int usedFallback = 0;

    if (mappingp(domainLocation))
    {
        if (function_exists("resolveSavedDomainLocation", this_object()))
        {
            mapping projection = 0;
            mixed resolveFailure = catch(projection =
                this_object()->resolveSavedDomainLocation(
                    domainLocation["owner"], domainLocation["holding"],
                    domainLocation["segment"]); nolog);
            if (!resolveFailure && mappingp(projection))
            {
                room = projection["room"];
            }
        }

        if (!objectp(room))
        {
            mixed loadFailure = catch(room =
                load_object(domainLocation["fallback"]); nolog);
            if (loadFailure)
            {
                room = 0;
            }
            usedFallback = 1;
        }
    }
    else if (stringp(location) && sizeof(location))
    {
        mixed loadFailure = catch(room = load_object(location); nolog);
        if (loadFailure)
        {
            room = 0;
        }
    }

    if (!objectp(room))
    {
        mixed loadFailure = catch(
            room = load_object(StartLocation()); nolog);
        if (loadFailure)
        {
            room = 0;
        }
        usedFallback = 1;
    }

    ret["room"] = room;
    ret["used fallback"] = usedFallback;

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string Gender(string newGender)
{
    if(newGender)
    {
        newGender = lower_case(newGender);
        if (member(({ "neuter", "male", "female" }), newGender) > -1)
        {
            gender = newGender;
        }
        else
        {
            raise_error("materialAttributes: gender can only be set to "
                "neuter, male, or female.\n");
        }
    }
    
    return gender;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string pronounByType(string type)
{
    string ret = 0;
    if (member(({ "neuter", "male", "female" }), gender) < 0)
    {
        gender = "neuter";
    }
    
    if(member(m_indices(genderPronouns[gender]), type) > -1)
    {
        ret = genderPronouns[gender][type];
    }
    else
    {
        raise_error("materialAttributes: Illegal gender pronoun request.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string Pronoun()
{ 
    return pronounByType("nominative");
}

/////////////////////////////////////////////////////////////////////////////
public string Objective()
{ 
    return pronounByType("dative");
}

/////////////////////////////////////////////////////////////////////////////
public string Possessive()
{ 
    return pronounByType("genitive");
}

/////////////////////////////////////////////////////////////////////////////
public string Reflexive()
{ 
    return pronounByType("reflexive");
}

/////////////////////////////////////////////////////////////////////////////
public varargs int Invisibility(int isInvis)
{
    // Invisibility is going to be overhauled.
    // For any but wizards, this is a boolean value -
    // you're either invisible or not. 
    // For wizards, this needs to be overloaded.
    if(isInvis && intp(isInvis))
    {
        invisibility = !invisibility;
    }
    
    return invisibility;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int Ghost(int isGhost)
{
    if(isGhost && intp(isGhost))
    {
        ghost = !ghost;
    }
    return ghost;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string MessageIn(string msg)
{
    if(msg && stringp(msg))
    {
        messageIn = msg;
    }
    else if(!messageIn || (messageIn == ""))
    {
        messageIn = "##Infinitive::arrive##";
    }
    return messageIn;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string MessageOut(string msg)
{
    if(msg && stringp(msg))
    {
        messageOut = msg;
    }
    else if (!messageOut || (messageOut == ""))
    {
        messageOut = "##Infinitive::leave##";
    }
    return messageOut;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string MagicalMessageIn(string msg)
{
    if(msg && stringp(msg))
    {
        magicalMessageIn = msg;
    }
    else if (!magicalMessageIn || (magicalMessageIn == ""))
    {
        magicalMessageIn = "##Infinitive::appear## in a puff of smoke";
    }
    return magicalMessageIn;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string MagicalMessageOut(string msg)
{
    if(msg && stringp(msg))
    {
        magicalMessageOut = msg;
    }
    else if (!magicalMessageOut || (magicalMessageOut == ""))
    {
        magicalMessageOut = "##Infinitive::vanish## in a puff of smoke";
    }
    return magicalMessageOut;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string MessageHome(string msg)
{
    if(msg && stringp(msg))
    {
        messageHome = msg;
    }
    else if (!messageHome || (messageHome == ""))
    {
        messageHome = "##Infinitive::go## home";
    }
    return messageHome;
}

/////////////////////////////////////////////////////////////////////////////
// This might be more appropriate only existing in the wizard 'class'
public varargs string MessageClone(string msg)
{
    if(msg && stringp(msg))
    {
        messageClone = msg;
    }
    else if (!messageClone || (messageClone == ""))
    {
        messageClone = "##Infinitive::create## something";
    }
    return messageClone;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string Title(string msg)
{
    if (msg && stringp(msg))
    {
        title = msg;
    }
    else if ((!title || (title == "")) && getModule("player"))
    {
        title = "the title-less";
    }
    else if(!title)
    {
        title = "";
    }

    return title;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string Pretitle(string msg)
{
    if(msg && stringp(msg))
    {
        pretitle = msg;
    }

    return pretitle;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string shortDescription()
{
    string ret;

    if (!shortDescription || (shortDescription == ""))
    {
        shortDescription = name;
    }
    ret = shortDescription;

    if (Invisibility())
    {
        ret = "";
    }
    if (Ghost())
    {
        ret = sprintf("ghost of %s", shortDescription);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
// Overload as needed!
public varargs string short(string newShort)
{
    if(newShort && stringp(newShort))
    {
        shortDescription = newShort;
    }
    else if (!shortDescription || (shortDescription == ""))
    {
        shortDescription = name;
    }
    string ret = "";

    int illumination = isIlluminated();

    if (this_player())
    {
        if (this_player()->hasTraitOfRoot("infravision") && (illumination < 7))
        {
            illumination = 7;
        }
        if (this_player()->hasTraitOfRoot("darkvision"))
        {
            illumination = 10;
        }
    }

    switch (illumination)
    {
        case 1:
        {
            ret = "A silhouette of something unidentifiable";
            break;
        }
        case 2..3:
        {
            object race = getModule("races");
            ret = "The silhouette of a " +
                (objectp(race) ? race->racialType() : "creature");
            break;
        }
        case 4:
        {
            ret = "The silhouette of a";

            object race = getModule("races");
            if (race && race->Race())
            {
                string raceName = to_string(race->apparentRace());
                ret += ((member(({ 'a', 'e', 'i', 'o', 'u' }), raceName[0]) > -1) ?
                    "n" : "") + " " + raceName;
            }
            else
            {
                ret += "n unknown creature";
            }
            break;
        }
        case 5..6:
        {
            object race = getModule("races");
            string raceName = "creature";
            if (race && race->Race())
            {
                raceName = to_string(race->apparentRace());
            }

            ret = sprintf("The silhouette of a %s %s", Gender(), raceName);
            break;
        }
        case 7..8:
        {
            object race = getModule("races");
            string raceName = "creature";
            if (race && race->Race())
            {
                raceName = to_string(race->apparentRace());
            }

            ret = sprintf("A %s %s", Gender(), raceName);
            break;
        }
        case 9..1000:
        {
            object traits = getModule("traits");
            string traitDesc = traits ? traits->activeShortDescription() : 0;

            if (traitDesc)
            {
                ret = sprintf("%s (%s)", traitDesc, capitalize(name));
            }
            else
            {
                ret = shortDescription;
            }
            break;
        }
    }
    if(Invisibility())
    {
        ret = "";
    }
    if(Ghost())
    {
        ret = sprintf("ghost of %s", shortDescription);
    }

    object combatObj = getModule("personas");
    if (combatObj && this_player())
    {
        ret += combatObj->getCombatComparison(combatObj, this_player());
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string *Aliases(string *newAliases)
{
    if(newAliases && pointerp(newAliases))
    {
        aliases = newAliases;
    }
    return aliases + ({ name });
}

/////////////////////////////////////////////////////////////////////////////
public nomask int addAlias(string newAlias)
{
    int ret = 0;
    if(newAlias && stringp(newAlias) && (member(aliases, newAlias) < 0))
    {
        aliases += ({ newAlias });
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int id(string item)
{
    string *aliasCheck = Aliases() + ({ RealName(), lower_case(RealName()) });
    if (this_object()->apparentRace())
    {
        aliasCheck += ({ this_object()->apparentRace() });
    }
    return (item && stringp(item) && aliasCheck && (member(aliasCheck, item) > -1));
}

/////////////////////////////////////////////////////////////////////////////
public nomask mixed queryProperty(string key)
{
    mixed ret = 0;
    if(key && stringp(key) && member(properties, key))
    {
        ret = properties[key];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setProperty(string key, mixed value)
{
    if(key && stringp(key))
    {
        properties[key] = value;
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void clearProperty(string key)
{
    if (key && stringp(key))
    {
        m_delete(properties, key);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int Age()
{
    return age;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs string ageString(int time)
{
    if (!time)
    {
        time = age;
    }

    // Eek! Magic numbers everywhere! As soon as I'm getting paid more than
    // $0/hr for this, I'll fix it...
    return sprintf("%s%s%s%s%s", 
        ((time / 31557600) ? sprintf("%d year%s ", (time / 31557600),
            ((time / 31557600) == 1) ? "" : "s") : ""),
        ((time / 86400) ? sprintf("%d day%s ", ((time % 31557600) / 86400),
            (((time % 31557600) / 86400) == 1) ? "" : "s") : ""),
        ((time / 3600) ? sprintf("%d hour%s ", ((time % 86400) / 3600),
            (((time % 86400) / 3600) == 1) ? "" : "s") : ""),
        ((time / 60) ? sprintf("%d minute%s ", ((time % 3600) / 60),
            (((time % 3600) / 60) == 1) ? "" : "s") : ""),
        sprintf("%d second%s", (time % 60), (((time % 60) == 1) ? "" : "s")));
}

/////////////////////////////////////////////////////////////////////////////
public varargs string description(string msg)
{
    if (msg && stringp(msg))
    {
        longDescription = msg;
    }

    return longDescription;
}

/////////////////////////////////////////////////////////////////////////////
private string basicLongDescription(object configuration, 
    string colorConfiguration)
{
    string ret;

    object traits = getModule("traits");
    string formDesc = traits ? traits->activeShortDescription() : 0;

    if (formDesc)
    {
        ret = configuration->decorate(
            sprintf("%s (%s)", formDesc, capitalize(name)),
            "name", "long description", colorConfiguration);
    }
    else
    {
        ret = capitalize(name);

        if (Pretitle())
        {
            ret = Pretitle() + " " + ret;
        }

        if (Title())
        {
            ret += " " + Title();
        }

        ret = configuration->decorate(ret, "name", "long description", 
            colorConfiguration);
    }

    ret += configuration->decorate(sprintf(" (%s)", Gender()),
        "gender", "long description", colorConfiguration);

    object race = getModule("races");
    if (formDesc)
    {
        ret += configuration->decorate(" (shapeshifted)",
            "race", "long description", colorConfiguration);
    }
    else if (race && race->Race())
    {
        ret += configuration->decorate(sprintf(" (%s)",
            race->apparentRace() ? race->apparentRace() : race->Race()),
            "race", "long description", colorConfiguration);
    }
    ret += "\n";

    if (formDesc)
    {
        ret += configuration->decorate(
            format(sprintf("Before you stands %s. Underneath the bestial "
                "form, you can recognize %s.", formDesc, capitalize(name)), 78),
            "description", "long description", colorConfiguration);
    }
    else if (longDescription && (longDescription != ""))
    {
        ret += configuration->decorate(format(longDescription, 78),
            "description", "long description", colorConfiguration);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string inventoryLongDescription(int brief, object configuration,
    string colorConfiguration)
{
    string ret = "";
    object inventory = getModule("inventory");
    if(inventory)
    {
        ret += inventory->inventoryDescription();

        if(!brief)
        {
            string inventoryText = inventory->inventoryText();

            if(inventoryText && inventoryText != "")
            {
                ret += configuration->decorate("    Carrying:\n",
                    "carry header", "long description", colorConfiguration) +
                    inventoryText;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public varargs string long(int brief)
{
    string colorConfiguration = this_object()->colorConfiguration();
    object configuration = getService("configuration");

    string ret = basicLongDescription(configuration, colorConfiguration);

    object wizard = call_other(this_object(), "isRealizationOf", "wizard");
    if(wizard)
    {
        ret += wizard->wizardInformation();
    }
    object settings = getModule("settings");
    if (settings)
    {
        ret += settings->displayRoles();
    }

    object combat = getModule("combat");
    if(combat)
    {
        ret += configuration->decorate(sprintf("%s %s\n", capitalize(Pronoun()),
            combat->healthDescription()), "health", "long description",
            colorConfiguration);
    }

    ret += inventoryLongDescription(brief, configuration, colorConfiguration);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int get()
{
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
static nomask varargs void materialAttributesHeartBeat(int ageAmount)
{
    age += ageAmount ? ageAmount : 2;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int canSee(int neededLevel)
{
    int ret = 0;
    int lightLevel = 0;

    object location = environment(this_object());
    if (location && !neededLevel)
    {
        neededLevel = location->minimumNeededLightLevel();
    }

    if (location)
    {
        lightLevel = location->isIlluminated();
    }

    if (lightLevel < neededLevel)
    {
        object *inventory = all_inventory(this_object());
        if (sizeof(inventory))
        {
            foreach(object item in inventory)
            {
                int itemLight = item->query("light");
                if (itemLight > lightLevel)
                {
                    lightLevel = itemLight;
                }
            }
        }
    }

    object traits = getModule("traits");
    if (traits && traits->hasTraitOfRoot("darkvision"))
    {
        lightLevel = 10;
    }

    return (!traits || (traits && (!traits->hasTraitOfRoot("blind")))) ?
        (lightLevel >= neededLevel) : 0;
}
