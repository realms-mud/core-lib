// /lib/modules/domains/trading/travelSelector.c
//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;
private string selectedDestination;
private object Port;
private int DestinationRequested;

/////////////////////////////////////////////////////////////////////////////
public void setPort(object port)
{
    Port = port;
}

/////////////////////////////////////////////////////////////////////////////
public void setDestination(string destination)
{
    selectedDestination = destination;
    DestinationRequested = 1;
}

/////////////////////////////////////////////////////////////////////////////
private void openConfirmation(string destination, mapping routeInfo,
    int travelCost)
{
    SubselectorObj = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    SubselectorObj->setDestination(destination);
    SubselectorObj->setRouteInfo(routeInfo);
    SubselectorObj->setTravelCost(travelCost);
    move_object(SubselectorObj, User);
    SubselectorObj->registerEvent(this_object());
    SubselectorObj->initiateSelector(User);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    Description = "Travel Planning";
    Type = "Travel";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object environment = environment(User);
    
    mapping routes = Port->getTradeRoutes();
    
    Data = ([]);
    int counter = 1;
    
    if (!sizeof(routes)) 
    {
        Data[to_string(counter++)] = ([
            "name": "No Routes Available",
            "type": "empty",
            "description": "There are no trade routes available from this port.",
            "canShow": 0
        ]);
    } 
    else 
    {
        string *destinations = m_indices(routes);
        foreach(string dest in destinations) 
        {
            mapping route = routes[dest];

            // Calculate travel cost based on distance
            int baseCost = route["days"] * 50;

            // Modify cost based on best available vehicle type at this port
            object *vehicles = User->getVehiclesAtLocation(
                Port->getPortName());
            if (sizeof(vehicles))
            {
                mapping blueprint = vehicles[0]->getBlueprint();
                if (mappingp(blueprint) && member(blueprint, "route type"))
                {
                    switch(blueprint["route type"])
                    {
                        case "maritime":
                        {
                            baseCost = to_int(baseCost * 0.8);
                            break;
                        }
                        case "river":
                        {
                            baseCost = to_int(baseCost * 0.9);
                            break;
                        }
                    }
                }
            }
            
            Data[to_string(counter++)] = ([
                "name": sprintf("%s (%s route)", capitalize(dest), route["type"]),
                "type": "destination",
                "destination": dest,
                "route_info": route,
                "travel_cost": baseCost,
                "description": sprintf("Travel to %s via %s route. Distance: %d days, "
                                     "Danger Level: %d%%, Cost: %d gold",
                                     capitalize(dest), route["type"], route["days"], 
                                     route["danger"], baseCost),
                "canShow": (getService("trading")->getTradingCash(User) >=
                    baseCost)
            ]);
        }
    }
    
    Data[to_string(counter++)] = ([
        "name": "Return to Previous Menu",
        "type": "exit", 
        "description": "Return to the main trading menu.",
        "canShow": 1
    ]);

    if (DestinationRequested)
    {
        DestinationRequested = 0;
        foreach(string selection in m_indices(Data))
        {
            if (Data[selection]["type"] == "destination" &&
                lower_case(Data[selection]["destination"]) ==
                    lower_case(selectedDestination) &&
                Data[selection]["canShow"])
            {
                string destination = Data[selection]["destination"];
                mapping routeInfo = Data[selection]["route_info"];
                int travelCost = Data[selection]["travel_cost"];
                Data = ([]);
                openConfirmation(destination, routeInfo, travelCost);
                break;
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User) 
    {
        ret = (Data[selection]["type"] == "exit");
        
        if (!ret && Data[selection]["canShow"] && 
            Data[selection]["type"] == "destination") 
        {
            selectedDestination = Data[selection]["destination"];
            
            openConfirmation(selectedDestination, Data[selection]["route_info"],
                Data[selection]["travel_cost"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller) 
{
    if (User) 
    {
        setUpUserForSelection();
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay() 
{
    return objectp(SubselectorObj);
}

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice) 
{
    string displayType = Data[choice]["canShow"] ? "choice enabled" : "choice disabled";
    
    string costInfo = "";
    if (Data[choice]["type"] == "destination" && !Data[choice]["canShow"]) 
    {
        costInfo = configuration->decorate(sprintf(" (Need %d gold)", 
                   Data[choice]["travel_cost"]), "note", "selector", colorConfiguration);
    }
    
    return sprintf("%s[%s]%s - %s%s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector", colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-35s", displayType, "selector", colorConfiguration),
        costInfo,
        displayDetails(choice));
}
