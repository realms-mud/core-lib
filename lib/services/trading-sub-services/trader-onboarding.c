//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask int isNewTrader(object user)
{
    mapping state = this_object()->getFinancialState(user);
    return objectp(user) && mappingp(state) &&
        !user->hasTradingFirmName() && !state["cash"] && !state["bank"] &&
        !state["debt"] && !sizeof(user->getCurrentLocation()) &&
        !sizeof(user->getVehicles()) && !user->hasTraderWarehouses() &&
        !sizeof(user->getActiveContracts());
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canSetupStartingChoice(object user, int choice)
{
    mapping state = this_object()->getFinancialState(user);
    return objectp(user) && mappingp(state) &&
        !user->getStartingChoice() && (choice == 1 || choice == 2) &&
        !user->hasTradingFirmName() && !state["cash"] && !state["bank"] &&
        !state["debt"] && !sizeof(user->getCurrentLocation()) &&
        !user->hasTraderWarehouses() &&
        !sizeof(user->getActiveContracts());
}

/////////////////////////////////////////////////////////////////////////////
private nomask string startingPortLocation()
{
    string ret = "";
    foreach (object port in this_object()->getAvailablePorts())
    {
        if (objectp(port) && !sizeof(ret))
        {
            string portName = port->getPortName();
            if (stringp(portName) && sizeof(portName))
            {
                ret = portName;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask object createStartingVehicle(object user, string location)
{
    object ret = 0;
    if (objectp(user) && stringp(location) && sizeof(location))
    {
        ret = clone_object("/lib/items/vehicle.c");
        ret->set("vehicle type", "wagon");
        ret->setLocation(location);
        ret->set("name", sprintf("Wagon #%d",
            sizeof(user->getVehicles()) + 1));
        ret->set("components", ([
            "frame": "basic wagon frame",
            "cargo1": "wagon cargo bed"
        ]));
        if (!user->addTraderVehicleState(ret))
        {
            destruct(ret);
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyStartingChoice(object user, int choice)
{
    int ret = 0;
    string location = user->getCurrentLocation();
    if (!sizeof(location))
    {
        location = startingPortLocation();
    }
    if (sizeof(location))
    {
        object *vehicles = user->getVehicles();
        object vehicle = sizeof(vehicles) ? vehicles[0] :
            createStartingVehicle(user, location);
        if (objectp(vehicle))
        {
            vehicle->setLocation(location);
            user->setCurrentLocation(location);
            user->ensureWarehouseState(location);
            mapping state = this_object()->getFinancialState(user);
            state["cash"] = choice == 1 ? 400 : 0;
            state["debt"] = choice == 1 ? 5000 : 0;
            if (this_object()->setFinancialState(user, state) &&
                user->setStartingChoice(choice))
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int requiresStartingChoice(object user)
{
    int ret = 0;
    if (objectp(user))
    {
        user->initializeTrader();
        if (!user->getStartingChoice())
        {
            if (isNewTrader(user))
            {
                ret = 1;
            }
            else
            {
                user->setStartingChoice(-1);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setupStartingChoice(object user, int choice)
{
    int ret = 0;
    if (objectp(user))
    {
        user->initializeTrader();
        if (canSetupStartingChoice(user, choice))
        {
            ret = applyStartingChoice(user, choice);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setFirmName(object user, string name)
{
    int ret = 0;
    if (objectp(user) && stringp(name) && sizeof(name))
    {
        ret = user->setTradingFirmName(name[0..22]);
    }
    return ret;
}
