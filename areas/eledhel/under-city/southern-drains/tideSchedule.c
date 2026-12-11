//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

private int PhaseDuration = 900;
private string *TidePhases = ({ "low", "rising", "high", "falling" });
private mapping WestIngress = ([
    "/areas/eledhel/under-city/southern-drains/22x7.c":
        "/areas/eledhel/under-city/southern-drains/21x7.c",
    "/areas/eledhel/under-city/southern-drains/23x7.c":
        "/areas/eledhel/under-city/southern-drains/22x7.c",
    "/areas/eledhel/under-city/southern-drains/24x7.c":
        "/areas/eledhel/under-city/southern-drains/23x7.c"
]);

/////////////////////////////////////////////////////////////////////////////
public string stateAt(int timestamp)
{
    int phase = (timestamp / PhaseDuration) % sizeof(TidePhases);
    string ret = TidePhases[phase];

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int isHighWaterAt(int timestamp)
{
    int ret = (stateAt(timestamp) == "high");

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int secondsUntilNextPhaseAt(int timestamp)
{
    int ret = PhaseDuration - (timestamp % PhaseDuration);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string statusAt(int timestamp)
{
    string phase = stateAt(timestamp);
    int minutes = (secondsUntilNextPhaseAt(timestamp) + 59) / 60;
    string unit = (minutes == 1) ? "minute" : "minutes";
    string ret = sprintf("The Drainwardens' tide board shows %s water; "
        "the phase changes in about %d %s. At high water the last three "
        "rooms flood. The route west stays open, and the Outfall Gate "
        "remains barred.\n", phase, minutes, unit);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int allowsEntryAt(string destination, string source, int timestamp)
{
    int ret = 1;

    if (isHighWaterAt(timestamp) && member(WestIngress, destination) &&
        WestIngress[destination] == source)
    {
        ret = 0;
    }

    return ret;
}
