//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/resource-site-claims.c";
virtual inherit "/lib/services/domains/sub-services/resource-site-workers.c";
virtual inherit "/lib/services/domains/sub-services/resource-site-stock.c";

public nomask int domainPendingProjectReferencesWorker(mapping holdings,
    string rosterId);
