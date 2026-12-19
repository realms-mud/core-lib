//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

protected mapping environmentalElements = ([
    "terrain":([]),
    "interior": ([]),
    "feature": ([]),
    "building": ([]),
    "item": ([]),
    "door": ([]),
    "objects": ([]),
    "persistent objects": ([]),
    "shop": 0,
    "cloned": 0,
    "description": ([]),
    "location text": ({ " is " }),
    "doors": ([]),
    "regions": ([])
]);

protected mapping aliasesToElements = ([]);
protected mapping exits = ([]);
protected mapping instances = ([]);

protected string uniqueIdentifier = 0;
private string WeatherExposure;

/////////////////////////////////////////////////////////////////////////////
protected nomask void resetEnvironmentData()
{
    WeatherExposure = 0;
    environmentalElements = ([
        "terrain":([]),
        "interior" : ([]),
        "feature" : ([]),
        "building" : ([]),
        "item" : ([]),
        "door": ([]),
        "objects" : ([]),
        "persistent objects" : ([]),
        "shop" : 0,
        "cloned" : 0,
        "description" : ([]),
        "location text" : ({ " is " }),
        "doors" : ([])
    ]);
    aliasesToElements = ([]);
    exits = ([]);
    instances = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setWeatherExposure(string exposure)
{
    if (member(({ "open", "sheltered", "window", "sealed" }),
        exposure) > -1)
    {
        WeatherExposure = exposure;
    }
    else
    {
        raise_error(sprintf("Environment: '%s' is not a valid weather "
            "exposure.\n", exposure));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask string weatherExposure()
{
    string ret = WeatherExposure;

    if (!ret)
    {
        ret = member(environmentalElements["item"], "window") ? "window" :
            (sizeof(environmentalElements["terrain"]) ? "open" :
                "sheltered");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isWeatherOutdoors()
{
    return sizeof(environmentalElements["terrain"]) &&
        !member(environmentalElements["terrain"], "legacy");
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string capitalizeSentences(string message)
{
    string ret = regreplace(message, "^[a-z]", #'upper_case, 1);
        ret = regreplace(ret, "[.!?] +[a-z]", #'upper_case, 1);
            ret = regreplace(ret, "  ", " ");
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setIdentifier(string newIdentifier)
{
    uniqueIdentifier = newIdentifier;
}
