//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/support/services/mockPlayer.c";

/////////////////////////////////////////////////////////////////////////////
protected int commitPlayerResourceSiteClaim(string player,
    string siteIdentity, string resourceId, string holding, mapping data)
{
    return load_object(
        "/lib/tests/support/services/resourceSiteClaimLedger.c")->commit(
            player, siteIdentity, resourceId, holding);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void resetClaimsForTesting()
{
    load_object(
        "/lib/tests/support/services/resourceSiteClaimLedger.c")->reset();
}
