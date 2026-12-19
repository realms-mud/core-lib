//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
protected mapping descriptionData = ([ ]);
protected string elementName = 0;
protected string displayName = 0;
protected string State = "default";
protected int suppressAction = 0;
protected string WeatherProfile;
private int hasAuthoredWeatherDescriptions;
private int hasDefaultWeatherDescriptions;
private mapping automaticWeatherConditions = ([]);
private string *WeatherDescriptionConditions = ({ "hail", "thunder",
    "snow", "sleet", "rain", "drizzle", "fog", "sunny" });

/////////////////////////////////////////////////////////////////////////////
public nomask varargs string currentState(string newState)
{
    if (newState && stringp(newState))
    {
        State = newState;
    }
    return State;
}

protected nomask void setWeatherProfile(string profile)
{
    object weather = getService("weather");

    if (weather && weather->isValidProfile(profile))
    {
        WeatherProfile = profile;
    }
    else
    {
        raise_error(sprintf("Environmental element %s in state %s has an "
            "invalid weather profile '%s'.\n", program_name(this_object()),
            currentState(), profile));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask string weatherProfile()
{
    return WeatherProfile;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string setupDescriptionForState(string state)
{
    if (!state)
    {
        state = "default";
    }

    if (!member(descriptionData, state))
    {
        descriptionData[state] = ([]);
    }
    return state;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs void addWeatherDescription(string condition,
    string *list, string state)
{
    if (member(WeatherDescriptionConditions, condition) < 0 ||
        !pointerp(list) || !sizeof(list) ||
        sizeof(filter(list, (: !stringp($1) || !sizeof($1) :))))
    {
        raise_error(sprintf("Environmental element %s has an invalid "
            "weather description for %O in state %O.\n",
            program_name(this_object()), condition, state));
    }

    state = setupDescriptionForState(state);
    if (!member(descriptionData[state], "weather descriptions"))
    {
        descriptionData[state]["weather descriptions"] = ([]);
    }
    descriptionData[state]["weather descriptions"][condition] = list + ({});
    if (member(automaticWeatherConditions, state))
    {
        m_delete(automaticWeatherConditions[state], condition);
    }
    hasAuthoredWeatherDescriptions = 1;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasWeatherResponses()
{
    return hasAuthoredWeatherDescriptions || hasDefaultWeatherDescriptions ||
        stringp(WeatherProfile);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addDefaultWeatherDescription(string condition,
    string description)
{
    string state = setupDescriptionForState("default");
    if (!member(descriptionData[state], "weather descriptions"))
    {
        descriptionData[state]["weather descriptions"] = ([]);
    }
    descriptionData[state]["weather descriptions"][condition] =
        ({ description });
    if (!member(automaticWeatherConditions, state))
    {
        automaticWeatherConditions[state] = ([]);
    }
    automaticWeatherConditions[state][condition] = 1;
    hasDefaultWeatherDescriptions = 1;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void addDefaultOutdoorWeatherDescriptions()
{
    string elementType = function_exists("Type", this_object()) ?
        call_other(this_object(), "Type") : "";

    if (!stringp(WeatherProfile) &&
        member(({ "terrain", "feature", "building", "item", "door" }),
            elementType) > -1)
    {
        mapping defaults = mappingp(descriptionData["default"]) &&
            mappingp(descriptionData["default"]["weather descriptions"]) ?
            descriptionData["default"]["weather descriptions"] : ([]);
        if (!member(defaults, "hail"))
        {
            addWeatherDescription("hail",
                ({ ", exposed to the falling hail" }));
        }
        if (!member(defaults, "thunder"))
        {
            addWeatherDescription("thunder",
                ({ ", beneath the rumble of thunder" }));
        }
        if (!member(defaults, "snow"))
        {
            addWeatherDescription("snow",
                ({ ", exposed to the falling snow" }));
        }
        if (!member(defaults, "sleet"))
        {
            addWeatherDescription("sleet",
                ({ ", exposed to the falling sleet" }));
        }
        if (!member(defaults, "rain"))
        {
            addWeatherDescription("rain",
                ({ ", exposed to the falling rain" }));
        }
        if (!member(defaults, "drizzle"))
        {
            addWeatherDescription("drizzle",
                ({ ", exposed to the falling drizzle" }));
        }
        if (!member(defaults, "fog"))
        {
            addWeatherDescription("fog",
                ({ ", veiled by the surrounding fog" }));
        }
        if (!member(defaults, "sunny"))
        {
            addWeatherDescription("sunny",
                ({ ", beneath the bright, clear sky" }));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *states()
{
    return m_indices(descriptionData) + ({});
}

/////////////////////////////////////////////////////////////////////////////
private nomask string parseSeasonDescription(string message, mapping data,
    int illuminationLevel)
{
    string ret = message;
    string season = getService("environment")->season();
    if (member(data, season) && (illuminationLevel >= 7))
    {
        ret += data[season][random(sizeof(data[season]))];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string parseTimeOfDayDetails(string message, mapping data)
{
    string ret = message;
    string season = getService("environment")->season();
    string timeOfDay = getService("environment")->timeOfDay();
    if (member(data, timeOfDay) && member(data[timeOfDay], season))
    {
        ret += data[timeOfDay][season][random(sizeof(data[timeOfDay][season]))];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string authoredWeatherDetail(mapping data,
    int illuminationLevel, mapping sample, string state)
{
    string ret = "";
    mapping details = mappingp(data["weather descriptions"]) ?
        data["weather descriptions"] : ([]);
    mapping defaults = mappingp(descriptionData["default"]) &&
        mappingp(descriptionData["default"]["weather descriptions"]) ?
        descriptionData["default"]["weather descriptions"] : ([]);
    mapping automatic = member(automaticWeatherConditions, state) ?
        automaticWeatherConditions[state] : ([]);
    mapping automaticDefaults = member(automaticWeatherConditions, "default") ?
        automaticWeatherConditions["default"] : ([]);
    int allowAutomatic = !mappingp(sample) ||
        !member(sample, "outdoors") || sample["outdoors"];

    if (illuminationLevel >= 7 && mappingp(sample) &&
        sample["available"] && sample["visible"])
    {
        foreach (string condition in WeatherDescriptionConditions)
        {
            string *variants = 0;
            if (member(details, condition) &&
                (!member(automatic, condition) || allowAutomatic))
            {
                variants = details[condition];
            }
            else if (member(defaults, condition) &&
                (!member(automaticDefaults, condition) || allowAutomatic))
            {
                variants = defaults[condition];
            }

            if (ret == "" && pointerp(variants) &&
                (sample["precipitationType"] == condition ||
                    ((condition == "hail" || condition == "thunder" ||
                        condition == "sunny") && sample[condition]) ||
                    (condition == "fog" &&
                        sample["systemFamily"] == "coastal fog")))
            {
                int episode = sample["systemId"] > 0 ? sample["systemId"] :
                    sample["worldMinute"] / 1440;
                ret = variants[episode % sizeof(variants)];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void suppressEntryMessage()
{
    suppressAction = 1;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int displayActionText()
{
    return !suppressAction;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string parseEntryAction(string message, mapping data)
{
    return !displayActionText() ? message : getService("environment")->getEntryMessage() + " " +
        message + ".";
}

/////////////////////////////////////////////////////////////////////////////
private nomask string parseAdjectives(string message, mapping data, 
    int illuminationLevel)
{
    string ret = message;

    if (member(data, "adjectives") && sizeof(data["adjectives"]) &&
        sizeof(regexp(({ message}), "##Adjective##")))
    {
        ret = regreplace(ret, "##Adjective##( *)", 
            (illuminationLevel > 5) ?
            data["adjectives"][random(sizeof(data["adjectives"]))] + "\\1" : "", 1);

        ret = regreplace(ret, "(^| +)(a|A) +([aeiouAEIOU][a-zA-Z]*)", "\\1\\2n \\3", 1);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected int displayEntryMessage()
{
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
protected string getDescriptionFromSet()
{
    return (member(descriptionData[State], "active light template") ?
        descriptionData[State]["active light template"] : "");
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs string parseTemplate(string template, mapping data,
    int illuminationLevel, mapping weatherContext, string weatherState)
{
    string ret = parseSeasonDescription(template, data, illuminationLevel);
    ret = parseTimeOfDayDetails(ret, data);

    string sense = mappingp(weatherContext) && weatherContext["sense"] ?
        weatherContext["sense"] : "summary";
    string detail = authoredWeatherDetail(data, illuminationLevel,
        weatherContext, weatherState ? weatherState : currentState());
    if (detail != "" && getService("weather")->consumeElementReaction(
        weatherContext, sense))
    {
        ret += detail;
    }
    if (displayEntryMessage())
    {
        ret = parseEntryAction(ret, data);
    }

    if (sizeof(regexp(({ template }), "##UseDescriptionSet##")))
    {
        ret = regreplace(ret, "##UseDescriptionSet##", 
            getDescriptionFromSet(), 1);
    }

    ret = parseAdjectives(ret, data, illuminationLevel);

    if (detail == "" && mappingp(weatherContext) && weatherProfile() &&
        (!member(weatherContext, "outdoors") || weatherContext["outdoors"] ||
            weatherContext["exteriorView"]))
    {
        string response = getService("weather")->elementWeatherResponse(
            weatherProfile(), weatherContext, sense);
        if (response != "")
        {
            ret += " " + response;
        }
    }
    return ret;
}
