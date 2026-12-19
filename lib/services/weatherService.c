//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private mapping zones = ([]);
private mapping atmosphericCache = ([]);
private string *cacheOrder = ({});
private mapping profileSurfaceCache = ([]);
private string *profileSurfaceCacheOrder = ({});
private int seed = 12051;

private mapping regionCache = ([]);
private string *climateTypes = ({ "temperate", "tropical", "arid",
    "continental", "polar", "highland" });

private int *temperateCoastalNormals = ({ 23, 24, 32, 43, 53, 62, 68,
    67, 60, 50, 40, 29 });
private int *temperateInlandNormals = ({ 18, 20, 30, 42, 54, 63, 68,
    67, 59, 47, 36, 24 });
private int *temperateNorthernCoastalNormals = ({ 17, 18, 27, 39, 50,
    59, 65, 64, 57, 47, 37, 25 });
private int *temperateNorthernInlandNormals = ({ 12, 15, 25, 38, 51,
    61, 66, 64, 55, 42, 30, 18 });
private int *temperateSouthernCoastalNormals = ({ 27, 28, 36, 47, 58,
    67, 73, 72, 65, 55, 45, 33 });
private int *temperateSouthernInlandNormals = ({ 21, 23, 34, 47, 60,
    69, 74, 72, 63, 50, 38, 26 });

private int samplesPerHour = 4;
private int cacheLimit = 2000;
private int daysPerYear = 365;
private int minutesPerDay = 1440;

private int *monthStarts = ({ 0, 31, 59, 90, 120, 151, 181, 212,
    243, 273, 304, 334 });
private int *monthLengths = ({ 31, 28, 31, 30, 31, 30, 31, 31, 30,
    31, 30, 31 });
private int *defaultMoistureNormals = ({ 58, 56, 55, 55, 58, 60, 62, 64,
    63, 61, 59, 58 });

/////////////////////////////////////////////////////////////////////////////
public nomask int isValidClimate(string climate)
{
    return stringp(climate) && member(climateTypes, climate) > -1;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validZoneData(mapping data)
{
    int ret = mappingp(data) && member(data, "x") && intp(data["x"]) &&
        member(data, "y") && intp(data["y"]) &&
        member(data, "elevation") && intp(data["elevation"]) &&
        member(data, "coastal") && intp(data["coastal"]) &&
        member(data, "climate") && isValidClimate(data["climate"]) &&
        member(data, "normals") && pointerp(data["normals"]) &&
        sizeof(data["normals"]) == 12;

    if (ret)
    {
        if (member(data, "warmWater"))
        {
            ret &&= intp(data["warmWater"]) &&
                member(({ 0, 1 }), data["warmWater"]) > -1;
        }
        foreach(mixed normal in data["normals"])
        {
            ret &&= intp(normal) && normal >= -100 && normal <= 150;
        }
        if (member(data, "moistureNormals"))
        {
            ret &&= pointerp(data["moistureNormals"]) &&
                sizeof(data["moistureNormals"]) == 12;
            if (ret)
            {
                foreach(mixed normal in data["moistureNormals"])
                {
                    ret &&= intp(normal) && normal >= 0 && normal <= 100;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping normalizedZoneData(mapping data)
{
    mapping ret = data + ([]);
    if (!member(ret, "moistureNormals"))
    {
        ret["moistureNormals"] = defaultMoistureNormals + ({});
    }
    else
    {
        ret["moistureNormals"] = ret["moistureNormals"] + ({});
    }
    if (!member(ret, "warmWater"))
    {
        ret["warmWater"] = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isValidZone(string zoneId)
{
    return stringp(zoneId) && sizeof(zoneId) &&
        member(zones, zoneId);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int registerZone(string zoneId, mapping data)
{
    int ret = 0;
    if (!stringp(zoneId) || !sizeof(zoneId) || !validZoneData(data))
    {
        raise_error("weatherService: Invalid weather zone metadata.\n");
    }
    else if (member(zones, zoneId))
    {
        mapping existing = zones[zoneId];
        mapping normalized = normalizedZoneData(data);
        int identical = existing["x"] == normalized["x"] &&
            existing["y"] == normalized["y"] &&
            existing["elevation"] == normalized["elevation"] &&
            existing["coastal"] == normalized["coastal"] &&
            existing["climate"] == normalized["climate"] &&
            existing["warmWater"] == normalized["warmWater"];

        for (int i = 0; i < 12; i++)
        {
            identical &&= existing["normals"][i] == normalized["normals"][i] &&
                existing["moistureNormals"][i] ==
                normalized["moistureNormals"][i];
        }

        if (!identical)
        {
            raise_error(sprintf("weatherService: Conflicting metadata for "
                "zone '%s'.\n", zoneId));
        }
        ret = 1;
    }
    else
    {
        zones[zoneId] = normalizedZoneData(data);
        zones[zoneId]["normals"] = data["normals"] + ({});
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *zoneIds()
{
    return sort_array(m_indices(zones), (: $1 < $2 :)) + ({});
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping normalizedRegionData(mapping data)
{
    mapping ret = data + ([]);
    if (!member(ret, "normals"))
    {
        if (ret["climate"] != "temperate")
        {
            raise_error("weatherService: Non-temperate regions must provide "
                "monthly normals.\n");
        }

        int latitudeBand = ret["y"] < 250 ? -1 :
            (ret["y"] > 420 ? 1 : 0);
        if (latitudeBand < 0)
        {
            ret["normals"] = ret["coastal"] ?
                temperateNorthernCoastalNormals :
                temperateNorthernInlandNormals;
        }
        else if (latitudeBand > 0)
        {
            ret["normals"] = ret["coastal"] ?
                temperateSouthernCoastalNormals :
                temperateSouthernInlandNormals;
        }
        else
        {
            ret["normals"] = ret["coastal"] ?
                temperateCoastalNormals : temperateInlandNormals;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void registerRegion(object region)
{
    if (!objectp(region) ||
        !function_exists("weatherZoneId", region) ||
        !function_exists("weatherZoneMetadata", region))
    {
        raise_error("weatherService: Invalid weather region object.\n");
    }

    string zoneId = region->weatherZoneId();
    mapping sourceMetadata = region->weatherZoneMetadata();
    if (!stringp(zoneId) || !sizeof(zoneId) || !mappingp(sourceMetadata))
    {
        raise_error("weatherService: Region weather metadata is missing.\n");
    }

    mapping metadata = normalizedRegionData(sourceMetadata);
    registerZone(zoneId, metadata);
    if (!member(regionCache, zoneId) || !objectp(regionCache[zoneId]))
    {
        regionCache[zoneId] = region;
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping zoneData(string zoneId)
{
    mapping ret = 0;
    if (member(regionCache, zoneId) &&
        objectp(regionCache[zoneId]) &&
        function_exists("weatherZoneMetadata", regionCache[zoneId]))
    {
        ret = normalizedZoneData(normalizedRegionData(
            regionCache[zoneId]->weatherZoneMetadata()));
    }
    else if (member(zones, zoneId))
    {
        ret = zones[zoneId] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isValidProfile(string profile)
{
    return member(({ "crowned-road", "deciduous-canopy", "exposed-roof",
        "glass-pane", "sheltered-flame" }), profile) > -1;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setSeed(int value)
{
    seed = value;
    atmosphericCache = ([]);
    cacheOrder = ({});
    profileSurfaceCache = ([]);
    profileSurfaceCacheOrder = ({});
}

/////////////////////////////////////////////////////////////////////////////
private nomask int stableValue(string text, int interval)
{
    int ret = (seed % 1000003 + 1000003) % 1000003;
    string key = sprintf("%s:%d", text, interval);

    for (int i = 0; i < sizeof(key); i++)
    {
        ret = (ret * 33 + key[i]) % 1000003;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int monthlyNormal(mapping zone, int day)
{
    int ret = zone["normals"][0];
    int month = 0;

    for (int i = 0; i < 12; i++)
    {
        if (day >= monthStarts[i])
        {
            month = i;
        }
    }

    int nextMonth = (month + 1) % 12;
    int daysIntoMonth = day - monthStarts[month];
    int monthLength = monthLengths[month];
    int difference = zone["normals"][nextMonth] -
        zone["normals"][month];
    ret = zone["normals"][month] +
        (difference * daysIntoMonth / monthLength);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int monthlyMoistureNormal(mapping zone, int day)
{
    int month = 0;
    for (int i = 0; i < 12; i++)
    {
        if (day >= monthStarts[i])
        {
            month = i;
        }
    }

    int nextMonth = (month + 1) % 12;
    int daysIntoMonth = day - monthStarts[month];
    int difference = zone["moistureNormals"][nextMonth] -
        zone["moistureNormals"][month];
    int ret = zone["moistureNormals"][month] +
        (difference * daysIntoMonth / monthLengths[month]);
    ret += zone["coastal"] ? 5 : -5;
    ret = ret < 0 ? 0 : (ret > 100 ? 100 : ret);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int dailyTemperatureChange(int hour, int range)
{
    int ret = 0;
    int elapsed = hour >= 15 ? hour - 15 : hour + 9;
    ret = range / 2 - (elapsed * range / 13);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string directionFrom(int value)
{
    string ret = "north";
    switch (value % 8)
    {
        case 0:
        {
            ret = "north";
            break;
        }
        case 1:
        {
            ret = "northeast";
            break;
        }
        case 2:
        {
            ret = "east";
            break;
        }
        case 3:
        {
            ret = "southeast";
            break;
        }
        case 4:
        {
            ret = "south";
            break;
        }
        case 5:
        {
            ret = "southwest";
            break;
        }
        case 6:
        {
            ret = "west";
            break;
        }
        case 7:
        {
            ret = "northwest";
            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping calculateAtmosphere(string zoneId, mapping zone,
    int worldMinute)
{
    int interval = worldMinute / (60 / samplesPerHour);
    int sampleMinute = interval * (60 / samplesPerHour);
    int day = (sampleMinute / minutesPerDay) % daysPerYear;
    int hour = (sampleMinute % minutesPerDay) / 60;
    int dailyRange = zone["coastal"] ? 16 : 22;
    int temperature = monthlyNormal(zone, day) +
        dailyTemperatureChange(hour, dailyRange) -
        (zone["elevation"] * 2 / 1000);
    int cloud = 10 + monthlyMoistureNormal(zone, day) / 3 +
        stableValue(zoneId, interval / 4) % 20;
    int precipitation = 0;
    int wind = 4 + stableValue(zoneId + "-wind", interval / 4) % 8;
    int gust = wind + 2;
    int visibility = 10;
    int thunder = 0;
    int hail = 0;
    int pressure = 1013;
    int frontId = -1;
    int frontFamily = 0;
    int frontDistance = 10000;
    int systemId = 0;
    string precipitationType = "none";
    string systemFamily = "none";
    string windFrom = directionFrom(
        stableValue("prevailing-wind", interval / 96) % 8);
    string advisory = "";

    int frontDuration = 6 * minutesPerDay;
    int frontPeriod = 14 * minutesPerDay;
    int frontIndex = sampleMinute / frontPeriod;
    int frontAge = sampleMinute - frontIndex * frontPeriod;

    if (frontAge <= frontDuration &&
        stableValue("coastal-low", frontIndex) % 100 < 65)
    {
        int centerX = 1640 - (frontAge * 35 / minutesPerDay);
        int centerY = 460 + stableValue("front-latitude", frontIndex) % 121 -
            60;
        frontDistance = abs(zone["x"] - centerX) +
            (abs(zone["y"] - centerY) / 2);
        if (frontDistance < 185)
        {
            frontId = frontIndex;
            frontFamily = 1;
            systemFamily = temperature < 45 && zone["coastal"] ?
                "coastal low" : "frontal low";
            systemId = frontIndex + 1;
            cloud = 55 + (185 - frontDistance) * 45 / 185;
            wind += 4 + (185 - frontDistance) / 15;
            gust = wind + 6 + stableValue("front-gust", frontIndex) % 12;
            pressure -= 6 + (185 - frontDistance) * 18 / 185;
            windFrom = zone["x"] >= centerX ? "northeast" : "northwest";

            if (frontDistance < 95)
            {
                precipitation = 1 + (95 - frontDistance) / 24;
                precipitation = precipitation > 4 ? 4 : precipitation;
            }
        }
    }

    if (zone["climate"] == "tropical" && zone["coastal"] &&
        zone["warmWater"] &&
        frontAge <= 5 * minutesPerDay &&
        stableValue("warm-basin-cyclone", frontIndex) % 100 < 5)
    {
        int centerX = 1610 - (frontAge * 24 / minutesPerDay);
        int centerY = 700 + stableValue("cyclone-track", frontIndex) % 101 -
            50;
        int cycloneDistance = abs(zone["x"] - centerX) +
            (abs(zone["y"] - centerY) / 2);

        if (cycloneDistance < 230)
        {
            frontId = frontIndex;
            frontFamily = 2;
            frontDistance = cycloneDistance;
            systemFamily = "hurricane";
            systemId = frontIndex + 100000;
            cloud = 80 + (230 - cycloneDistance) * 20 / 230;
            wind = 25 + (230 - cycloneDistance) / 5;
            gust = wind + 15 + stableValue("cyclone-gust", frontIndex) % 25;
            precipitation = cycloneDistance < 180 ? 4 : 2;
            pressure -= 18 + (230 - cycloneDistance) * 25 / 230;
            windFrom = "northeast";
        }
    }

    int cellInterval = sampleMinute / (3 * 60);
    if (precipitation == 0 && temperature > 55 &&
        stableValue(zoneId + "-cell", cellInterval) % 100 < 8)
    {
        precipitation = 2;
        cloud = 70;
        wind += 5;
        gust = wind + 8;
        thunder = 1;
        systemId = stableValue(zoneId + "-cell-id", cellInterval) + 1;
        systemFamily = "thunderstorm";
    }

    if (precipitation > 0)
    {
        if (temperature <= 30)
        {
            precipitationType = "snow";
        }
        else if (temperature <= 35 && precipitation >= 2)
        {
            precipitationType = "sleet";
        }
        else if (temperature > 35 && precipitation == 1)
        {
            precipitationType = "drizzle";
        }
        else
        {
            precipitationType = "rain";
        }
    }

    if (systemFamily == "thunderstorm")
    {
        thunder = precipitation >= 2;
        hail = thunder && temperature >= 38 && temperature <= 70 &&
            stableValue(zoneId + "-hail", cellInterval) % 100 < 30;
    }

    if (zone["coastal"] && cloud >= 50 && wind < 9 && hour < 7)
    {
        visibility = 3;
        systemFamily = "coastal fog";
        if (!systemId)
        {
            systemId = stableValue(zoneId + "-fog", interval / 4) + 1;
        }
    }
    else if (precipitation >= 3)
    {
        visibility = 5;
    }

    if (precipitationType == "snow")
    {
        advisory = "Snow is falling.";
    }
    else if (systemFamily == "hurricane")
    {
        advisory = "A tropical cyclone is affecting the region.";
    }
    else if (thunder)
    {
        advisory = hail ? "Thunder and hail are possible." :
            "Thunder is possible.";
    }

    int humidity = monthlyMoistureNormal(zone, day) + cloud / 3;
    humidity = humidity < 10 ? 10 : (humidity > 100 ? 100 : humidity);

    mapping ret = ([
        "available": 1,
        "zone": zoneId,
        "climate": zone["climate"],
        "worldMinute": sampleMinute,
        "validFrom": sampleMinute,
        "validUntil": sampleMinute + (60 / samplesPerHour),
        "temperature": temperature,
        "temperatureUnit": "F",
        "dewPoint": temperature - ((100 - humidity) / 5),
        "dewPointUnit": "F",
        "pressure": pressure,
        "pressureUnit": "hPa",
        "humidity": humidity,
        "humidityUnit": "%",
        "cloudCover": cloud,
        "precipitationType": precipitationType,
        "precipitationIntensity": precipitation,
        "windFrom": windFrom,
        "windSpeed": wind,
        "windGust": gust,
        "windUnit": "mph",
        "visibility": visibility,
        "thunder": thunder,
        "hail": hail,
        "surfaceSnow": 0,
        "surfaceIce": 0,
        "systemId": systemId,
        "systemFamily": systemFamily,
        "frontDistance": frontDistance,
        "advisory": advisory,
        "sunny": cloud < 20 && hour >= 7 && hour < 19
    ]);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping atmosphericSample(string zoneId, mapping zone,
    int worldMinute)
{
    int bucket = worldMinute / (60 / samplesPerHour);
    string key = sprintf("%s:%d", zoneId, bucket);
    mapping ret = 0;

    if (member(atmosphericCache, key))
    {
        ret = atmosphericCache[key] + ([]);
    }
    else
    {
        ret = calculateAtmosphere(zoneId, zone, worldMinute);
        atmosphericCache[key] = ret + ([]);
        cacheOrder += ({ key });

        if (sizeof(cacheOrder) > cacheLimit)
        {
            m_delete(atmosphericCache, cacheOrder[0]);
            cacheOrder = cacheOrder[1..];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping calculateSurface(string zoneId, mapping zone,
    int worldMinute)
{
    int snow = 0;
    int wetness = 0;
    int ice = 0;
    int step = 360;
    int firstMinute = worldMinute - (7 * minutesPerDay);
    firstMinute = firstMinute < 0 ? 0 : firstMinute;

    for (int minute = firstMinute; minute <= worldMinute; minute += step)
    {
        mapping sample = atmosphericSample(zoneId, zone, minute);
        if (sample["precipitationType"] == "snow" &&
            sample["temperature"] <= 34)
        {
            snow += sample["precipitationIntensity"] * 2;
            wetness += sample["precipitationIntensity"];
        }
        else if (member(({ "rain", "drizzle" }),
            sample["precipitationType"]) > -1)
        {
            wetness += sample["precipitationIntensity"] * 2;
        }
        else
        {
            wetness -= 1;
        }

        if (sample["temperature"] > 34)
        {
            snow -= sample["temperature"] > 45 ? 3 : 1;
        }
        else if (sample["temperature"] <= 32 && wetness > 0)
        {
            ice += 1;
        }

        snow = snow < 0 ? 0 : (snow > 24 ? 24 : snow);
        wetness = wetness < 0 ? 0 : (wetness > 24 ? 24 : wetness);
        ice = ice < 0 ? 0 : (ice > 12 ? 12 : ice);
    }

    return ([
        "surfaceSnow": snow,
        "surfaceWetness": wetness,
        "surfaceIce": ice
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping surfaceForProfile(string zoneId, mapping zone,
    int worldMinute, string profile, string exposure)
{
    int snow = 0;
    int wetness = 0;
    int ice = 0;
    int snowRate = 1;
    int meltRate = 2;
    int rainRate = 1;
    int blocked = member(({ "sheltered", "overhead-cover", "sealed" }),
        exposure) > -1;
    int step = 360;
    int firstMinute = worldMinute - (7 * minutesPerDay);
    mapping ret;
    string key = sprintf("%s:%s:%s:%d", zoneId, profile, exposure,
        worldMinute / (60 / samplesPerHour));

    if (member(profileSurfaceCache, key))
    {
        ret = profileSurfaceCache[key] + ([]);
    }
    else
    {
        switch (profile)
        {
            case "deciduous-canopy":
            {
                snowRate = 2;
                meltRate = 4;
                rainRate = 1;
                break;
            }
            case "exposed-roof":
            {
                snowRate = 2;
                meltRate = 3;
                rainRate = 2;
                break;
            }
            case "crowned-road":
            {
                snowRate = 1;
                meltRate = 2;
                rainRate = 2;
                break;
            }
            default:
            {
                snowRate = 1;
                meltRate = 2;
                rainRate = 1;
                break;
            }
        }

        firstMinute = firstMinute < 0 ? 0 : firstMinute;
        firstMinute = (firstMinute / step) * step;
        for (int minute = firstMinute; minute <= worldMinute;
            minute += step)
        {
            mapping sample = atmosphericSample(zoneId, zone, minute);
            int previousSnow = snow;
            if (!blocked && sample["precipitationType"] == "snow" &&
                sample["temperature"] <= 34)
            {
                snow += sample["precipitationIntensity"] * snowRate;
                wetness += sample["precipitationIntensity"];
            }
            else if (!blocked && member(({ "rain", "drizzle" }),
                sample["precipitationType"]) > -1)
            {
                wetness += sample["precipitationIntensity"] * rainRate;
            }

            if (sample["temperature"] > 34 && snow > 0)
            {
                int melted = sample["temperature"] > 45 ?
                    meltRate * 2 : meltRate;
                snow = snow > melted ? snow - melted : 0;
                wetness += previousSnow - snow;
            }

            wetness = wetness > 0 ? wetness - 1 : 0;
            if (sample["temperature"] <= 32 && wetness > 0)
            {
                ice += wetness > 2 ? 2 : 1;
                wetness--;
            }

            snow = snow > 24 ? 24 : snow;
            wetness = wetness > 24 ? 24 : wetness;
            ice = ice > 12 ? 12 : ice;
        }

        ret = ([
            "surfaceSnow": snow,
            "surfaceWetness": wetness,
            "surfaceIce": ice
        ]);
        profileSurfaceCache[key] = ret + ([]);
        profileSurfaceCacheOrder += ({ key });
        if (sizeof(profileSurfaceCacheOrder) > cacheLimit)
        {
            m_delete(profileSurfaceCache, profileSurfaceCacheOrder[0]);
            profileSurfaceCacheOrder = profileSurfaceCacheOrder[1..];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping weatherAt(string zoneId, int worldMinute)
{
    mapping ret = ([
        "available": 0,
        "reason": "unsupported world time"
    ]);

    if (!isValidZone(zoneId))
    {
        ret["reason"] = "unknown weather zone";
    }
    else if (intp(worldMinute) && worldMinute >= 0)
    {
        mapping zone = zoneData(zoneId);
        if (mappingp(zone))
        {
            ret = atmosphericSample(zoneId, zone, worldMinute);
            ret += calculateSurface(zoneId, zone, worldMinute);
            ret["surfaceReplayHorizonMinutes"] = 7 * minutesPerDay;
            ret["sunny"] = ret["cloudCover"] < 20 &&
                ((worldMinute % minutesPerDay) / 60) >= 7 &&
                ((worldMinute % minutesPerDay) / 60) < 19;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping weatherForEnvironment(object room, int worldMinute)
{
    mapping ret = ([
        "available": 0,
        "reason": "environment has no configured weather zone",
        "exposure": "sheltered"
    ]);

    if (objectp(room) && function_exists("getRegion", room))
    {
        object region = room->getRegion();
        if (objectp(region) && function_exists("weatherZoneId", region))
        {
            string zoneId = region->weatherZoneId();
            if (isValidZone(zoneId))
            {
                ret = weatherAt(zoneId, worldMinute);
                ret["exposure"] = function_exists("weatherExposure", room) ?
                    room->weatherExposure() : "open";
                ret["visible"] = ret["exposure"] == "open" ||
                    ret["exposure"] == "window";
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping zoneMetadata(string zoneId)
{
    mapping ret = 0;
    mapping zone = zoneData(zoneId);
    if (mappingp(zone))
    {
        ret = zone + ([]);
        ret["normals"] = zone["normals"] + ({});
        ret["moistureNormals"] = zone["moistureNormals"] + ({});
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping weatherNowForEnvironment(object room)
{
    return weatherForEnvironment(room,
        getService("environment")->worldMinute());
}

/////////////////////////////////////////////////////////////////////////////
public nomask string describeWeather(mapping sample)
{
    string ret = "";

    if (mappingp(sample) && member(sample, "available") &&
        sample["available"])
    {
        if (sample["precipitationType"] == "snow")
        {
            ret = "Snow falls through the air";
        }
        else if (sample["precipitationType"] == "sleet")
        {
            ret = "Sleet patters against the ground";
        }
        else if (sample["precipitationType"] == "drizzle")
        {
            ret = "A light drizzle falls across the area";
        }
        else if (sample["precipitationType"] == "rain")
        {
            ret = "Rain falls across the area";
        }
        else if (sample["visibility"] <= 3)
        {
            ret = "A low fog limits the view";
        }
        else if (sample["cloudCover"] >= 75)
        {
            ret = "Heavy clouds cover the sky";
        }
        else if (sample["cloudCover"] >= 45)
        {
            ret = "Clouds gather overhead";
        }
        else if (sample["sunny"])
        {
            ret = "The sky is clear in the daylight";
        }
        else if (sample["cloudCover"] < 20)
        {
            ret = "The sky is clear";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int consumeElementReaction(mapping sample, string sense)
{
    int ret = 1;
    if (sense == "summary" && mappingp(sample["reactionBudget"]))
    {
        mapping budget = sample["reactionBudget"];
        ret = budget["remaining"] > 0;
        if (ret)
        {
            budget["remaining"]--;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string elementWeatherResponse(string profile,
    mapping sample, string sense)
{
    string ret = "";

    if (isValidProfile(profile) && mappingp(sample) &&
        member(sample, "available") && sample["available"])
    {
        if (member(sample, "zone") && member(zones, sample["zone"]) &&
            member(sample, "worldMinute") &&
            member(sample, "exposure"))
        {
            mapping surface = surfaceForProfile(sample["zone"],
                zoneData(sample["zone"]), sample["worldMinute"], profile,
                sample["exposure"]);
            sample["surfaceSnow"] = surface["surfaceSnow"];
            sample["surfaceWetness"] = surface["surfaceWetness"];
            sample["surfaceIce"] = surface["surfaceIce"];
        }

        if (profile == "crowned-road")
        {
            if (sample["surfaceIce"] > 0)
            {
                ret = "Patches of ice remain on the road";
            }
            else if (member(({ "rain", "drizzle" }),
                sample["precipitationType"]) > -1 &&
                member(({ "sheltered", "overhead-cover", "sealed" }),
                    sample["exposure"]) < 0)
            {
                ret = "Rainwater runs along the road's drainage channels";
            }
            else if (sample["surfaceSnow"] > 0 &&
                sample["temperature"] > 32)
            {
                ret = "Meltwater runs along the road margins";
            }
            else if (sample["surfaceSnow"] >= 4)
            {
                ret = "Snow gathers along the road margins";
            }
            else if (sample["precipitationType"] == "snow")
            {
                ret = "The road's crown stays dark beneath the first flakes";
            }
        }
        else if (profile == "deciduous-canopy")
        {
            if (sample["precipitationType"] == "snow")
            {
                ret = "Flakes catch among the oak branches";
            }
            else if (sample["surfaceSnow"] > 0)
            {
                ret = "Snow remains caught among the oak branches";
            }
            else if (member(({ "rain", "drizzle" }),
                sample["precipitationType"]) > -1)
            {
                ret = "Rain patters through the oak canopy";
            }
        }
        else if (profile == "exposed-roof")
        {
            if (sample["precipitationType"] == "snow")
            {
                ret = "Snow softens the sound on the warehouse roof";
            }
            else if (sample["precipitationType"] != "none")
            {
                ret = "Rain drums against the warehouse roof";
            }
            else if (sample["surfaceWetness"] > 0)
            {
                ret = "Water still drips from the warehouse eaves";
            }
        }
        else if (profile == "glass-pane" &&
            sample["exposure"] == "window" && sample["visible"])
        {
            if (sample["visibility"] <= 3)
            {
                ret = "Fog softens the view beyond the glass";
            }
            else if (sample["precipitationType"] == "snow")
            {
                ret = "Snow sweeps past the outside of the glass";
            }
            else if (sample["precipitationType"] != "none")
            {
                ret = "Rain tracks down the outside of the glass";
            }
        }

        if (sense == "inspection" && ret == "" &&
            profile == "glass-pane" && sample["exposure"] == "window" &&
            sample["visible"])
        {
            ret = "The glass looks out on the same weather beyond the room";
        }

        if (ret != "" && !consumeElementReaction(sample, sense))
        {
            ret = "";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping weatherDiagnostics(string zoneId, int worldMinute,
    string profile, string exposure)
{
    mapping sample = weatherAt(zoneId, worldMinute);
    mapping ret = ([
        "available": sample["available"],
        "zone": zoneId,
        "worldMinute": worldMinute,
        "reason": member(sample, "reason") ? sample["reason"] : "",
        "metadata": zoneMetadata(zoneId)
    ]);

    if (sample["available"])
    {
        ret["sample"] = sample;
        ret["surfaceReplayHorizonMinutes"] =
            sample["surfaceReplayHorizonMinutes"];
        ret["systemId"] = sample["systemId"];
        ret["systemFamily"] = sample["systemFamily"];
        ret["frontDistance"] = sample["frontDistance"];
        if (isValidProfile(profile))
        {
            sample["exposure"] = exposure;
            ret["elementResponse"] = elementWeatherResponse(profile, sample,
                "inspection");
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string weatherSummary(mapping sample)
{
    string ret = "";

    if (sample["available"] && sample["visible"])
    {
        ret = describeWeather(sample);
        if (sample["surfaceSnow"] > 0)
        {
            ret += (ret != "" ? ". " : "") +
                "Snow remains on the ground";
        }
        if (sample["surfaceIce"] > 0)
        {
            ret += (ret != "" ? ". " : "") +
                "Patches of ice remain underfoot";
        }
        if (ret != "")
        {
            ret += ".";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string weatherDescriptionForEnvironment(object room,
    int worldMinute)
{
    mapping sample = weatherForEnvironment(room, worldMinute);
    return weatherSummary(sample);
}

/////////////////////////////////////////////////////////////////////////////
public nomask string weatherReport(object room)
{
    mapping sample = weatherNowForEnvironment(room);
    string ret = "";

    if (!sample["available"])
    {
        ret = "The weather is not known here.\n";
    }
    else if (!sample["visible"])
    {
        ret = "You cannot observe the weather from here.\n";
    }
    else
    {
        string sky = describeWeather(sample);
        if (!sky)
        {
            sky = "The weather is fair";
        }
        ret = sprintf("%s. The air is %d F with %d%% humidity and pressure "
            "at %d hPa. Winds from the %s blow at %d mph, gusting to %d mph. "
            "Visibility is %d miles.",
            capitalize(sky), sample["temperature"], sample["humidity"],
            sample["pressure"], sample["windFrom"], sample["windSpeed"],
            sample["windGust"], sample["visibility"]);
        if (sample["precipitationType"] != "none")
        {
            ret += sprintf(" Precipitation intensity is %d on a four-point "
                "scale.", sample["precipitationIntensity"]);
        }
        if (sample["advisory"] != "")
        {
            ret += " " + sample["advisory"];
        }
        ret += "\n";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void create()
{
    registerZone("synthetic-warm-basin", ([
        "climate": "tropical",
        "x": 1570,
        "y": 700,
        "elevation": 0,
        "coastal": 1,
        "warmWater": 1,
        "normals": ({ 76, 77, 79, 81, 83, 85, 86, 86, 85, 82, 79, 77 })
    ]));
}
