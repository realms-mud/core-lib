//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Service;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Service = clone_object("/lib/services/weatherService.c");
    Service.setSeed(73);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Service);
}

/////////////////////////////////////////////////////////////////////////////
void PilotZonesAreRegistered()
{
    ExpectTrue(Service.isValidZone("eledhel-headlands"));
    ExpectTrue(Service.isValidZone("evenholt-inland"));
    ExpectTrue(Service.isValidZone("tirwen-orchards"));
    ExpectTrue(Service.isValidZone("synthetic-warm-basin"));
}

/////////////////////////////////////////////////////////////////////////////
void EvenholtRegionsUseTheInlandWeatherZone()
{
    string *regionPaths = ({
        "/areas/evenholt/grounds/region.c",
        "/areas/evenholt/river-celebuin/region.c",
        "/areas/evenholt/manor/region.c",
        "/areas/evenholt/manor-cellar/region.c",
        "/areas/evenholt/limestone-caves/region.c"
    });

    foreach(string regionPath in regionPaths)
    {
        object region = load_object(regionPath);
        ExpectEq("evenholt-inland", region->weatherZoneId(),
            sprintf("%s uses the inland comparison zone", regionPath));
    }
}

/////////////////////////////////////////////////////////////////////////////
void IdenticalZoneRegistrationIsHarmless()
{
    ExpectTrue(Service.registerZone("fixture", ([
        "climate": "temperate",
        "x": 100,
        "y": 200,
        "elevation": 0,
        "coastal": 1,
        "normals": ({ 40, 42, 45, 50, 58, 65, 70, 69, 62, 54, 46, 41 })
    ])));
    ExpectTrue(Service.registerZone("fixture", ([
        "climate": "temperate",
        "x": 100,
        "y": 200,
        "elevation": 0,
        "coastal": 1,
        "normals": ({ 40, 42, 45, 50, 58, 65, 70, 69, 62, 54, 46, 41 })
    ])));
}

/////////////////////////////////////////////////////////////////////////////
void ConflictingZoneRegistrationRaisesAnError()
{
    Service.registerZone("fixture", ([
        "climate": "temperate",
        "x": 100,
        "y": 200,
        "elevation": 0,
        "coastal": 1,
        "normals": ({ 40, 42, 45, 50, 58, 65, 70, 69, 62, 54, 46, 41 })
    ]));
    string err = catch(Service.registerZone("fixture", ([
        "climate": "temperate",
        "x": 101,
        "y": 200,
        "elevation": 0,
        "coastal": 1,
        "normals": ({ 40, 42, 45, 50, 58, 65, 70, 69, 62, 54, 46, 41 })
    ])); nolog);
    ExpectTrue(stringp(err) && sizeof(err));
}

/////////////////////////////////////////////////////////////////////////////
void ConflictingMoistureNormalsRaiseAnError()
{
    mapping metadata = ([
        "climate": "temperate",
        "x": 100,
        "y": 200,
        "elevation": 0,
        "coastal": 1,
        "normals": ({ 40, 42, 45, 50, 58, 65, 70, 69, 62, 54, 46, 41 }),
        "moistureNormals": ({ 58, 56, 55, 55, 58, 60, 62, 64, 63, 61,
            59, 58 })
    ]);
    Service.registerZone("moisture-fixture", metadata);
    metadata["moistureNormals"][0] = 90;

    string err = catch(Service.registerZone("moisture-fixture", metadata));
    ExpectTrue(stringp(err) && sizeof(err));
}

/////////////////////////////////////////////////////////////////////////////
void HurricanesRequireAnExplicitWarmWaterSource()
{
    Service.registerZone("ineligible-tropical-coast", ([
        "climate": "tropical",
        "x": 1570,
        "y": 700,
        "elevation": 0,
        "coastal": 1,
        "normals": ({ 76, 77, 79, 81, 83, 85, 86, 86, 85, 82, 79, 77 })
    ]));

    int foundHurricane = 0;
    for (int frontIndex = 0; frontIndex < 200 && !foundHurricane;
        frontIndex++)
    {
        int worldMinute = frontIndex * 14 * 1440 + 1440;
        mapping eligible = Service.weatherAt("synthetic-warm-basin",
            worldMinute);
        if (eligible["systemFamily"] == "hurricane")
        {
            mapping ineligible = Service.weatherAt(
                "ineligible-tropical-coast", worldMinute);
            ExpectTrue(ineligible["systemFamily"] != "hurricane",
                "tropical coastline alone cannot generate a hurricane");
            foundHurricane = 1;
        }
    }

    ExpectTrue(foundHurricane,
        "the synthetic warm-water basin produces a deterministic hurricane");
}

/////////////////////////////////////////////////////////////////////////////
void OneFrontReachesTheCoastBeforeTheInlandZone()
{
    int coastArrival = -1;
    int inlandArrival = -1;
    for (int frontIndex = 0; frontIndex < 80 &&
        (coastArrival < 0 || inlandArrival < 0); frontIndex++)
    {
        for (int day = 0; day <= 6 &&
            (coastArrival < 0 || inlandArrival < 0); day++)
        {
            int worldMinute = frontIndex * 14 * 1440 +
                day * 1440 + 720;
            mapping coast = Service.weatherAt("eledhel-headlands",
                worldMinute);
            mapping inland = Service.weatherAt("evenholt-inland",
                worldMinute);
            if (coast["systemId"] == frontIndex + 1 &&
                coast["precipitationType"] != "none" && coastArrival < 0)
            {
                coastArrival = worldMinute;
            }
            if (inland["systemId"] == frontIndex + 1 &&
                inland["precipitationType"] != "none" && inlandArrival < 0)
            {
                inlandArrival = worldMinute;
            }
        }
    }

    ExpectTrue(coastArrival >= 0,
        "the shared front produces precipitation at the coastal zone");
    ExpectTrue(inlandArrival > coastArrival,
        "the same front arrives in the inland zone later");
}

/////////////////////////////////////////////////////////////////////////////
void WeatherQueryIsStableAndDoesNotAdvanceTime()
{
    object calendar = getService("environment");
    int worldMinute = calendar->worldMinute();
    mapping first = Service.weatherAt("eledhel-headlands", 1000000);
    mapping second = Service.weatherAt("eledhel-headlands", 1000000);

    ExpectTrue(first["available"]);
    ExpectEq(first, second);
    ExpectEq("F", first["temperatureUnit"]);
    ExpectEq("F", first["dewPointUnit"]);
    ExpectEq("%", first["humidityUnit"]);
    ExpectEq("hPa", first["pressureUnit"]);
    ExpectEq("mph", first["windUnit"]);
    ExpectTrue(member(first, "frontDistance"));
    ExpectEq(worldMinute, calendar->worldMinute());
    destruct(calendar);
}

/////////////////////////////////////////////////////////////////////////////
void UnknownZonesAreUnavailableInsteadOfFair()
{
    mapping sample = Service.weatherAt("unmapped-place", 1000000);

    ExpectFalse(sample["available"]);
    ExpectEq("unknown zone or unsupported world time", sample["reason"]);
}

/////////////////////////////////////////////////////////////////////////////
void PilotSceneryDeclaresValidatedWeatherProfiles()
{
    object road = load_object("/lib/environment/features/paths/road.c");
    object trees =
        load_object("/lib/environment/features/trees/oak-stand.c");
    object warehouse =
        load_object("/lib/environment/buildings/trades/warehouse.c");
    object window =
        load_object("/lib/environment/items/lighting/window.c");

    ExpectEq("crowned-road", road->weatherProfile());
    ExpectEq("deciduous-canopy", trees->weatherProfile());
    ExpectEq("exposed-roof", warehouse->weatherProfile());
    ExpectEq("glass-pane", window->weatherProfile());
}

/////////////////////////////////////////////////////////////////////////////
void ProfileResponseSeparatesCurrentRainFromResidualSnow()
{
    mapping sample = ([
        "available": 1,
        "exposure": "open",
        "visible": 1,
        "precipitationType": "rain",
        "surfaceSnow": 0,
        "surfaceIce": 0,
        "surfaceWetness": 4,
        "visibility": 10
    ]);

    ExpectEq("Rainwater runs along the road's drainage channels",
        Service.elementWeatherResponse("crowned-road", sample, "summary"));

    sample["precipitationType"] = "none";
    sample["surfaceSnow"] = 6;
    ExpectEq("Snow gathers along the road margins",
        Service.elementWeatherResponse("crowned-road", sample, "inspection"));
}

/////////////////////////////////////////////////////////////////////////////
void RoadWeatherResponsesCoverTheFiveSnowAndThawSnapshots()
{
    mapping sample = ([
        "available": 1,
        "visible": 1,
        "exposure": "open",
        "temperature": 25,
        "cloudCover": 10,
        "sunny": 0,
        "precipitationType": "none",
        "surfaceSnow": 0,
        "surfaceIce": 0,
        "surfaceWetness": 0
    ]);

    ExpectEq("", Service.elementWeatherResponse("crowned-road", sample,
        "summary"), "dry winter has no snow response");

    sample["precipitationType"] = "snow";
    ExpectEq("The road's crown stays dark beneath the first flakes",
        Service.elementWeatherResponse("crowned-road", sample, "summary"),
        "snowfall begins before it sticks");

    sample["surfaceSnow"] = 6;
    ExpectEq("Snow gathers along the road margins",
        Service.elementWeatherResponse("crowned-road", sample, "summary"),
        "accumulated snow gathers along the margins");

    string activeSnow = Service.weatherSummary(sample);
    ExpectTrue(strstr(activeSnow, "Snow falls") > -1,
        "the atmospheric summary reports active snowfall");
    ExpectTrue(strstr(activeSnow, "Snow remains on the ground") > -1,
        "the atmospheric summary also reports existing snow cover");

    sample["precipitationType"] = "none";
    string clearWeather = Service.weatherSummary(sample);
    ExpectTrue(strstr(clearWeather, "Snow falls") < 0,
        "clearing weather no longer reports falling snow");
    ExpectTrue(strstr(clearWeather, "Snow remains on the ground") > -1,
        "clearing weather retains the ground-cover description");

    sample["temperature"] = 40;
    sample["surfaceSnow"] = 2;
    sample["surfaceWetness"] = 5;
    ExpectEq("Meltwater runs along the road margins",
        Service.elementWeatherResponse("crowned-road", sample, "summary"),
        "thaw reports runoff as snow cover recedes");
}

/////////////////////////////////////////////////////////////////////////////
void RoomSummaryWeatherReactionsAreBudgetedButInspectionsAreNot()
{
    mapping budget = ([ "remaining": 2 ]);
    mapping sample = ([
        "available": 1,
        "visible": 1,
        "exposure": "open",
        "precipitationType": "rain",
        "surfaceSnow": 0,
        "surfaceIce": 0,
        "surfaceWetness": 4,
        "reactionBudget": budget
    ]);

    ExpectTrue(Service.elementWeatherResponse("crowned-road", sample,
        "summary") != "");
    ExpectTrue(Service.elementWeatherResponse("deciduous-canopy", sample,
        "summary") != "");
    ExpectEq("", Service.elementWeatherResponse("exposed-roof", sample,
        "summary"));
    ExpectEq(0, budget["remaining"]);
    ExpectTrue(Service.elementWeatherResponse("exposed-roof", sample,
        "inspection") != "");
}

/////////////////////////////////////////////////////////////////////////////
void DiagnosticsIncludeZoneMetadataAndElementResponse()
{
    mapping diagnostic = Service.weatherDiagnostics("eledhel-headlands",
        1000000, "crowned-road", "open");

    ExpectTrue(diagnostic["available"]);
    ExpectEq("temperate", diagnostic["metadata"]["climate"]);
    ExpectEq(12, sizeof(diagnostic["metadata"]["normals"]));
    ExpectEq(12, sizeof(diagnostic["metadata"]["moistureNormals"]));
    ExpectTrue(member(diagnostic, "frontDistance"));
    ExpectTrue(member(diagnostic, "elementResponse"));
}

