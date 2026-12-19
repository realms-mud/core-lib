//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/environment/modules/environment/core.c";
virtual inherit "/lib/environment/modules/environment/legacy.c";
virtual inherit "/lib/environment/modules/environment/state.c";
virtual inherit "/lib/environment/modules/environment/harvest.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{

}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getLocation(mixed location, string exposure)
{
    mapping elementLocation = 0;
    if (stringp(location))
    {
        elementLocation = getService("environment")->getLocation(location);
    }
    else if (getService("environment")->isValidLocation(location))
    {
        elementLocation = location;
    }

    if (exposure)
    {
        if (member(({ "open", "sheltered", "window", "sealed",
            "overhead-cover", "windward", "leeward" }), exposure) < 0)
        {
            raise_error(sprintf("ERROR in environment.c: '%s' is not a valid "
                "weather exposure.\n", exposure));
        }
        else if (elementLocation)
        {
            elementLocation = elementLocation + ([]);
            elementLocation["weather exposure"] = exposure;
        }
    }

    if (location && !elementLocation)
    {
        raise_error(sprintf("ERROR in environment.c: '%O' is not a valid "
            "location.\n", location));
    }
    return elementLocation;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void setUpAliases(string element, string type)
{
    object environmentalObj =
        getService("environment")->environmentalObject(element, type);

    foreach(string state in environmentalObj->states())
    {
        if (!member(aliasesToElements, state))
        {
            aliasesToElements[state] = ([]);
        }
        foreach(string alias in environmentalObj->aliases(state))
        {
            aliasesToElements[state][alias] = program_name(environmentalObj);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs int addEnvironmentalElement(string element,
    string type, mixed location, string exposure)
{
    int ret = 1;
    int isFilePath = stringp(element) && sizeof(element) &&
        ((element[0] == '/') || (strstr(element, "/") > -1));
    if (!getService("environment")->isValidEnvironmentItem(element, type))
    {
        ret = isFilePath &&
            getService("environment")->registerElement(element, type);
        if (ret)
        {
            object elementObj = load_object(element);
            elementObj->setUpForEnvironment(currentState(), this_object());
            addHarvestInformation(elementObj);

            element = elementObj->Name();

            if (location && !elementObj->description())
            {
                raise_error(sprintf("ERROR in environment.c: You cannot specify a "
                    "direction for '%s' as it has no description.\n", element));
            }
        }
        else if(isFilePath && (file_size(element) > 0) &&
            getService("environment")->isValidEnvironmentItem(load_object(element)->Name(), type))
        {
            raise_error(sprintf("ERROR in environment.c: Unable to register '%s'. "
                "A conflicting item with that name already exists.\n", element));
        }
        else if (isFilePath)
        {
            raise_error(sprintf("ERROR in environment.c: Unable to register '%s'. "
                "Be sure that the file exists and inherits a valid environmental "
                "element.\n", element));
        }
        else
        {
            ret = 0;
        }
    }

    ret &&= getService("environment")->isValidEnvironmentItem(element, type);
    if (ret)
    {
        if (!member(environmentalElements[type], element))
        {
            environmentalElements[type][element] = ({});
        }

        environmentalElements[type][element] =
            m_indices(mkmapping(environmentalElements[type][element] +
                ({ getLocation(location, exposure) }) - ({ 0 })));
        setUpAliases(element, type);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setTerrain(string terrain)
{
    if (sizeof(environmentalElements["terrain"]) ||
        sizeof(environmentalElements["interior"]))
    {
        raise_error("ERROR in environment.c: Only one terrain OR one "
            "interior can be set.\n");
    }
    else if (!addEnvironmentalElement(terrain, "terrain", "none"))
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid terrain.\n", terrain));
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setInterior(string interior)
{
    if (sizeof(environmentalElements["terrain"]) ||
        sizeof(environmentalElements["interior"]))
    {
        raise_error("ERROR in environment.c: Only one terrain OR one "
            "interior can be set.\n");
    }
    else if (!addEnvironmentalElement(interior, "interior", "none"))
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid interior.\n", interior));
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs void addFeature(string feature, mixed location)
{
    if (!addEnvironmentalElement(feature, "feature", location))
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid feature.\n", feature));
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs void addFeatureWithWeatherExposure(string feature,
    mixed location, string exposure)
{
    if (!addEnvironmentalElement(feature, "feature", location, exposure))
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid feature.\n", feature));
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs void addItem(string item, mixed location)
{
    if (!addEnvironmentalElement(item, "item", location))
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid item.\n", item));
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs void addItemWithWeatherExposure(string item,
    mixed location, string exposure)
{
    if (!addEnvironmentalElement(item, "item", location, exposure))
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid item.\n", item));
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs void addObject(string file, string state)
{
    if (!state)
    {
        state = "default";
    }

    if (stringp(file) && (file_size(file) > 0))
    {
        if (!member(environmentalElements["objects"], state))
        {
            environmentalElements["objects"][state] = ({});
        }
        environmentalElements["objects"][state] += ({ file });
    }
    else
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid file.\n", file));
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask varargs void addPersistentObject(string file, string state)
{
    if (!state)
    {
        state = "default";
    }

    if (stringp(file) && (file_size(file) > 0))
    {
        if (!member(environmentalElements["persistent objects"], state))
        {
            environmentalElements["persistent objects"][state] = ({});
        }
        environmentalElements["persistent objects"][state] += ({ file });
    }
    else
    {
        raise_error(sprintf("ERROR in environment.c: '%s' is not a "
            "valid file.\n", file));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isEnvironmentalElement(string item)
{
    return member(aliasesToElements, currentState()) &&
        member(aliasesToElements[currentState()], item);
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getEnvironmentalElement(string item)
{
    object ret = 0;

    if (isEnvironmentalElement(item))
    {
        if (isLegacyEnvironment())
        {
            ret = load_object("/lib/environment/items/legacyItem.c");
            ret->setItemData(item, aliasesToElements["default"][item]);
            ret->currentState("default");
        }
        else
        {
            ret = load_object(aliasesToElements[currentState()][item]);
            ret->currentState(currentState());
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string inspectEnvironmentalElement(string item, object viewer,
    int brief)
{
    string ret = "";
    object element = getEnvironmentalElement(item);
    object weatherService = getService("weather");

    if (element)
    {
        int outdoors = isWeatherOutdoors();
        mapping weatherContext = weatherService ?
            weatherService->weatherNowForEnvironment(this_object()) : 0;
        if (mappingp(weatherContext))
        {
            weatherContext["outdoors"] = outdoors;
            weatherContext["sense"] = "inspection";
        }

        string exposure = 0;
        int ambiguousExposure = 0;
        int exteriorView = 0;
        string elementName = element->Name();

        foreach(string type in ({ "feature", "item", "building", "door" }))
        {
            if (member(environmentalElements[type], elementName))
            {
                foreach(mapping location in
                    environmentalElements[type][elementName])
                {
                    string placementExposure =
                        member(location, "weather exposure") ?
                        location["weather exposure"] :
                        (outdoors ? weatherExposure() :
                            (element->weatherProfile() == "glass-pane" &&
                                weatherExposure() == "window" ? "window" :
                                "sheltered"));
                    if (member(location, "weather exposure") &&
                        placementExposure == "window")
                    {
                        exteriorView = 1;
                    }

                    if (!exposure)
                    {
                        exposure = placementExposure;
                    }
                    else if (exposure != placementExposure)
                    {
                        ambiguousExposure = 1;
                    }
                }
            }
        }

        if (!exposure)
        {
            exposure = outdoors ? weatherExposure() :
                (element->weatherProfile() == "glass-pane" &&
                    weatherExposure() == "window" ? "window" :
                    "sheltered");
            exteriorView = !outdoors && exposure == "window";
        }

        if (weatherContext && weatherContext["available"] &&
            element->hasWeatherResponses() && !ambiguousExposure)
        {
            weatherContext["exposure"] = exposure;
            weatherContext["visible"] = outdoors ?
                (exposure == "open" || exposure == "window") :
                (exposure == "window" && (exteriorView ||
                    (element->weatherProfile() == "glass-pane" &&
                        weatherExposure() == "window")));
            weatherContext["exteriorView"] = !outdoors &&
                weatherContext["visible"];
            ret = element->long(brief, this_object(), weatherContext);
        }
        else
        {
            ret = element->long(brief);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string getlocationText()
{
    return environmentalElements["location text"][
        random(sizeof(environmentalElements["location text"]))];
}

/////////////////////////////////////////////////////////////////////////////
protected string getElementDescriptions(string type, int illuminationLevel,
    mapping weatherContext)
{
    string ret = "";

    if (member(environmentalElements, type) &&
        sizeof(environmentalElements[type]))
    {
        string *elements = sort_array(
            m_indices(environmentalElements[type]), (: $1 > $2 :));
        foreach(string element in elements)
        {
            object elementObj = 
                getService("environment")->environmentalObject(element,
                    type);
            if (elementObj && 
                (!this_player() || elementObj->elementIsAvailable(this_player())))
            {
                mapping placementGroups = ([]);
                mapping windowExposures = ([]);
                mapping *placements = environmentalElements[type][element];
                int outdoors = isWeatherOutdoors();
                int roomHasWindow = weatherExposure() == "window";
                int useWeather = elementObj->hasWeatherResponses() &&
                    mappingp(weatherContext) && weatherContext["available"];

                if (useWeather && sizeof(placements))
                {
                    foreach(mapping placement in placements)
                    {
                        string exposure =
                            member(placement, "weather exposure") ?
                            placement["weather exposure"] :
                            (outdoors ? weatherExposure() :
                                (elementObj->weatherProfile() ==
                                    "glass-pane" && roomHasWindow ?
                                    "window" : "sheltered"));
                        if (!member(placementGroups, exposure))
                        {
                            placementGroups[exposure] = ({});
                        }
                        placementGroups[exposure] += ({ placement });
                        if (member(placement, "weather exposure") &&
                            placement["weather exposure"] == "window")
                        {
                            windowExposures[exposure] = 1;
                        }
                    }
                }
                else
                {
                    string exposure = useWeather ?
                        weatherContext["exposure"] : "";
                    placementGroups[exposure] = placements;
                }

                string *exposures = sort_array(m_indices(placementGroups),
                    (: $1 < $2 :));
                foreach(string exposure in exposures)
                {
                    string directions = "";
                    mapping *group = placementGroups[exposure];

                    if (sizeof(group))
                    {
                        string *locations = ({});
                        foreach(mapping location in group)
                        {
                            locations += ({ location["description"] });
                        }
                        directions = " to the " +
                            implode(sort_array(locations,
                                (: $1 > $2 :)), ", ");
                        directions = regreplace(directions,
                            ",([^,]+)$", " and\\1");
                    }

                    mapping elementWeather = weatherContext;
                    if (useWeather)
                    {
                        elementWeather = weatherContext + ([]);
                        elementWeather["sense"] = "summary";
                        elementWeather["outdoors"] = outdoors;
                        elementWeather["exposure"] =
                            exposure != "" ? exposure :
                            weatherContext["exposure"];
                        elementWeather["exteriorView"] = !outdoors &&
                            elementWeather["exposure"] == "window" &&
                            (elementObj->weatherProfile() == "glass-pane" ||
                                member(windowExposures, exposure));
                        elementWeather["visible"] = outdoors ?
                            member(({ "open", "window" }),
                                elementWeather["exposure"]) > -1 :
                            elementWeather["exteriorView"];
                    }

                    string elementDescription =
                        elementObj->description(currentState(),
                            illuminationLevel, this_object(), elementWeather);

                    if (elementDescription && (elementDescription != ""))
                    {
                        ret += directions +
                            (elementObj->displayActionText() ?
                                getlocationText() : " ") +
                            elementDescription + ".";
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void resetData()
{
    pruneStateObjects();
    resetEnvironmentData();

    Setup();
}

/////////////////////////////////////////////////////////////////////////////
protected varargs string getBaseDescriptionForType(string type,
    int illuminationLevel, mapping weatherContext, int doNotRecurse)
{
    string ret = 0;
    if (member(environmentalElements, type) && sizeof(environmentalElements[type]))
    {
        string element = m_indices(environmentalElements[type])[0];
        object base = getService("environment")->environmentalObject(element,
            type);
        if (base)
        {
            ret = base->description(currentState(), illuminationLevel,
                this_object(), base->hasWeatherResponses() &&
                    mappingp(weatherContext) ? weatherContext + ([]) : 0);
        }
        else if (!doNotRecurse)
        {
            // This will re-load the environment's data in the event that
            // the service has been reset.
            resetData();
            ret = getBaseDescriptionForType(type, illuminationLevel,
                weatherContext, 1);
        }
        else
        {
            raise_error(sprintf("ERROR in environment.c: Failed to load "
                "%s '%s'.\n", type, element));
        }
    }
    return ret;
}
