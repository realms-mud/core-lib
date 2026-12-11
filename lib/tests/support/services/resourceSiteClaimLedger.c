//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

private mapping claims = ([]);

/////////////////////////////////////////////////////////////////////////////
public nomask int commit(string player, string siteIdentity,
    string resourceId, string holding)
{
    int ret = 0;
    mapping claim = mappingp(claims[siteIdentity]) ?
        claims[siteIdentity] : 0;
    if (!mappingp(claim))
    {
        claims[siteIdentity] = ([
            "owner": lower_case(player),
            "resource id": resourceId,
            "holding": holding
        ]);
        ret = 1;
    }
    else
    {
        ret = claim["owner"] == lower_case(player) &&
            claim["resource id"] == resourceId &&
            claim["holding"] == holding;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void reset()
{
    claims = ([]);
}
