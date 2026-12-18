//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private mapping holdings = ([]);
private string siteIdentity;
private string playerName;
private int failSave;
private int saveCalls;

/////////////////////////////////////////////////////////////////////////////
public void setup(string name, string identity, mapping workOrder)
{
    playerName = name;
    siteIdentity = identity;
    holdings = ([
        "test holding": ([
            "resource site work orders": ([
                identity: workOrder
            ])
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public string Name()
{
    return playerName;
}

/////////////////////////////////////////////////////////////////////////////
public string RealName()
{
    return playerName;
}

/////////////////////////////////////////////////////////////////////////////
public string getPlayerResourceSiteClaimOwner(string identity)
{
    return identity == siteIdentity ? playerName : 0;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getDomainHoldingsForService()
{
    return holdings;
}

/////////////////////////////////////////////////////////////////////////////
public mapping snapshotDomainDataForService()
{
    return ([ "holdings": holdings ]);
}

/////////////////////////////////////////////////////////////////////////////
public void savePlayerDomains(string player, mapping data)
{
    saveCalls++;
    if (failSave)
    {
        raise_error("Test resource-site snapshot save failure.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
public void failSaveForTest(int value)
{
    failSave = value;
}

/////////////////////////////////////////////////////////////////////////////
public int saveCallsForTest()
{
    return saveCalls;
}
