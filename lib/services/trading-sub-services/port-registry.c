//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

private mapping ports = ([]);

/////////////////////////////////////////////////////////////////////////////
public nomask void registerPort(object port)
{
    if (objectp(port) && port->isPort())
    {
        string portName = port->getPortName();
        if ((!member(ports, portName) || !objectp(ports[portName])) &&
            portName != "Unknown Port")
        {
            ports[portName] = port;
        }
    }
    else
    {
        raise_error(sprintf("tradingService.c: Invalid port object (%O).\n",
            port));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getPort(string portName)
{
    object ret = 0;
    if (member(ports, portName) && objectp(ports[portName]))
    {
        ret = ports[portName];
    }
    else
    {
        m_delete(ports, portName);
        raise_error(sprintf("tradingService.c: Port '%s' is not registered."
            "\n", portName));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public object *getAvailablePorts()
{
    object *ret = ({});
    foreach (string portName in m_indices(ports))
    {
        object port = ports[portName];
        if (objectp(port))
        {
            ret += ({ port });
        }
        else
        {
            m_delete(ports, portName);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void create()
{
    if (!sizeof(ports))
    {
        string *portFiles = get_dir(
            "/lib/modules/domains/trading/ports/*.c", 0x10) -
            ({ "/lib/modules/domains/trading/ports/.",
                "/lib/modules/domains/trading/ports/.." });
        foreach (string portFile in portFiles)
        {
            object port = load_object(portFile);
            if (objectp(port) && port->isPort())
            {
                this_object()->registerPort(port);
            }
        }
    }
}
