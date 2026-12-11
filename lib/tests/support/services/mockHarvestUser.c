//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
public nomask string getPlayerResourceSiteClaimOwner(string siteIdentity)
{
    string ret = stringp(siteIdentity) ? "test owner" : 0;
    return ret;
}
