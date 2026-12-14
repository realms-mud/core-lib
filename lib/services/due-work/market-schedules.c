//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_MARKETS_PER_PASS 64
#define MARKET_CHECK_INTERVAL 300
#define MAX_MARKET_PERIODS_PER_PASS 8

private nosave int lastMarketScheduleCheck = 0;
private nosave int marketCursor = 0;

/////////////////////////////////////////////////////////////////////////////
private nomask void logMarketScheduleFailure(string portName,
    string commodity, mixed failure)
{
    object logger = getService("log");
    if (objectp(logger))
    {
        catch(logger->log("DBERROR", sprintf(
            "Market schedule failed for %s/%s: %O (%s)\n",
            portName, commodity, failure, ctime(time()))); nolog);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void advanceMarketSchedule(object port, string commodity,
    int now)
{
    mixed failure = catch(
        port->advanceLocalMarketSchedule(commodity, now,
            MAX_MARKET_PERIODS_PER_PASS); nolog);
    if (failure)
    {
        logMarketScheduleFailure(port->getPortName(), commodity, failure);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping *collectMarketScheduleEntries(object *ports)
{
    mapping *ret = ({});
    foreach (object port in ports)
    {
        if (objectp(port) &&
            function_exists("getScheduledLocalMarketItems", port) &&
            function_exists("advanceLocalMarketSchedule", port))
        {
            string *items = ({});
            mixed itemsError = catch(
                items = port->getScheduledLocalMarketItems(); nolog);
            if (itemsError)
            {
                logMarketScheduleFailure(port->getPortName(), "catalog",
                    itemsError);
            }
            else if (pointerp(items))
            {
                foreach (string commodity in items)
                {
                    if (stringp(commodity) && sizeof(commodity))
                    {
                        ret += ({ ([
                            "port": port,
                            "commodity": commodity
                        ]) });
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int processMarketScheduleBatch(object *ports, int now)
{
    int ret = 0;
    mapping *schedules = collectMarketScheduleEntries(ports);
    int totalSchedules = sizeof(schedules);
    int start = totalSchedules ? marketCursor % totalSchedules : 0;
    int count = totalSchedules < MAX_MARKETS_PER_PASS ?
        totalSchedules : MAX_MARKETS_PER_PASS;

    for (int index = 0; index < count; index++)
    {
        mapping schedule = schedules[(start + index) % totalSchedules];
        advanceMarketSchedule(schedule["port"], schedule["commodity"], now);
        ret++;
    }
    if (totalSchedules > 0)
    {
        marketCursor = (start + count) % totalSchedules;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processLocalMarketSchedules(int now)
{
    int ret = 0;
    if (now - lastMarketScheduleCheck >= MARKET_CHECK_INTERVAL)
    {
        lastMarketScheduleCheck = now;
        object trading = getService("trading");
        if (objectp(trading))
        {
            object *ports = ({});
            mixed portsError = catch(ports = trading->getAvailablePorts();
                nolog);
            if (portsError)
            {
                logMarketScheduleFailure("registry", "catalog",
                    portsError);
            }
            else
            {
                ret = processMarketScheduleBatch(ports, now);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processLocalMarketSchedulesForTesting(object *ports,
    int now)
{
    int ret = 0;
    object caller = previous_object();
    int testCaller = objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0;
    if (pointerp(ports) && now > 0 &&
        (member(inherit_list(this_object()),
            "/secure/simulated-efuns/testing.c") > -1 || testCaller))
    {
        lastMarketScheduleCheck = now;
        ret = processMarketScheduleBatch(ports, now);
    }
    return ret;
}
