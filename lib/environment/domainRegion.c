//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/environment/modules/regions/core.c";
virtual inherit "/lib/environment/modules/regions/domain.c";
virtual inherit "/lib/environment/modules/regions/map.c";

private int setupCompleted = 0;

/////////////////////////////////////////////////////////////////////////////
public string regionName()
{
    return RegionName;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string regionType()
{
    return RegionType;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int regionLevel()
{
    return RegionLevel;
}

/////////////////////////////////////////////////////////////////////////////
public int xDimension()
{
    return MaxX;
}

/////////////////////////////////////////////////////////////////////////////
public int yDimension()
{
    return MaxY;
}

/////////////////////////////////////////////////////////////////////////////
public string entryPoint()
{
    return EntryPoint;
}

/////////////////////////////////////////////////////////////////////////////
public string entryDirection()
{
    return EnterFrom;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getEnvironment(string location)
{
    object ret = 0;
    int x = to_int(regreplace(location, "([0-9]+)x[0-9]+$", "\\1", 1));
    int y = to_int(regreplace(location, "^[0-9]+x([0-9]+)$", "\\1", 1));
    string coordinate = sprintf("%dx%d", x, y);

    if (isDomainRegion() && x >= 0 && y >= 0 && x < MaxX && y < MaxY &&
        location == coordinate && isDomainSegment(coordinate) &&
        member(grid, x) && member(grid[x], y) &&
        mappingp(grid[x][y]) && objectp(grid[x][y]["environment"]))
    {
        ret = grid[x][y]["environment"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
}

/////////////////////////////////////////////////////////////////////////////
public nomask void create()
{
    if (!setupCompleted)
    {
        Setup();
        setupCompleted = 1;
    }
}
