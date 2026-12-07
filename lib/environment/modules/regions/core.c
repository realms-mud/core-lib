//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
protected int MaxX = 25;
protected int MaxY = 10;
protected int roomCount = 0;

protected string RegionName = 0;
protected string RegionType = 0;
protected string EnterFrom = 0;
protected string EntryPoint = 0;
protected string WeatherZoneId = 0;
protected mapping WeatherZoneData = 0;
protected int RegionLevel = 0;

protected mapping grid = ([ ]);
protected mapping *rooms = ({ });
protected mapping *decorators = ({ });
protected int *entry = ({ });

protected string *availableDirections = ({ "north", "south", "east", "west" });
protected mapping oppositeDirection = ([
    "north": "south",
    "south": "north",
    "west": "east",
    "east": "west",
    "northwest": "southeast",
    "northeast": "southwest",
    "southeast": "northwest",
    "southwest": "northeast"
]);

protected object RegionService = getService("region");

/////////////////////////////////////////////////////////////////////////////
public nomask void setWeatherZone(string zoneId)
{
    object weather = getService("weather");
    mapping metadata = 0;
    if (objectp(weather) && function_exists("zoneMetadata", weather))
    {
        metadata = weather->zoneMetadata(zoneId);
    }

    if (mappingp(metadata))
    {
        WeatherZoneId = zoneId;
        WeatherZoneData = metadata + ([]);
        weather->registerRegion(this_object());
    }
    else
    {
        raise_error(sprintf("Region: '%s' has no registered weather data.\n",
            zoneId));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setWeatherLocation(string zoneId, string climate,
    int x, int y, int elevation, int coastal)
{
    object weather = getService("weather");
    mapping metadata = ([
        "climate": climate,
        "x": x,
        "y": y,
        "elevation": elevation,
        "coastal": coastal
    ]);

    if (!objectp(weather) || !function_exists("registerRegion", weather) ||
        !function_exists("isValidClimate", weather))
    {
        raise_error("Region: Weather service is unavailable.\n");
    }
    else if (!weather->isValidClimate(climate))
    {
        raise_error(sprintf("Region: '%s' is not a supported climate.\n",
            climate));
    }
    else
    {
        WeatherZoneId = zoneId;
        WeatherZoneData = metadata;
        weather->registerRegion(this_object());
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask string weatherZoneId()
{
    return WeatherZoneId;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping weatherZoneMetadata()
{
    return mappingp(WeatherZoneData) ? WeatherZoneData + ([]) : 0;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs string getDirectionOfEntry(string enterFrom)
{
    string exitTo = 0;
    if (sizeof(entry))
    {
        if (entry[0] == 0)
        {
            exitTo = "east";
        }
        else if (entry[0] == (MaxX - 1))
        {
            exitTo = "west";
        }
        else if (entry[1] == 0)
        {
            exitTo = "north";
        }
        else if (entry[1] == (MaxY - 1))
        {
            exitTo = "south";
        }

        if (enterFrom)
        {
            exitTo = oppositeDirection[enterFrom];
        }
    }
    return exitTo;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getEnterFromDirection(string direction)
{
    string ret = 0;
    if (member(oppositeDirection, direction))
    {
        ret = oppositeDirection[direction];
    }
    else
    {
        raise_error("The specified direction must be one of: north, south "
            "east, or west.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getEntryCoordinates()
{
    string ret = 0;
    if (sizeof(entry))
    {
        ret = sprintf("%dx%d", entry[0], entry[1]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string regionIdentifier()
{
    return regreplace(sprintf("%s-%s", RegionName, 
        EntryPoint ? EntryPoint : getEntryCoordinates()), 
        "[^A-Za-z0-9-_]", "-", 1);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping coordinateToMapping(int x, int y)
{
    mapping ret = 0;
    
    if ((x >= 0) && (y >= 0) && (x < MaxX) && (y < MaxY) &&
        (sizeof(grid) > x) && (sizeof(grid[x]) > y))
    {
        ret = grid[x][y];
    }
    
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int *getEntry()
{
    return entry + ({});
}
