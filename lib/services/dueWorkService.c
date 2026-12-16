//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/due-work/domain-production.c";
virtual inherit "/lib/services/due-work/offline-resource-sites.c";
virtual inherit "/lib/services/due-work/offline-hull-work.c";
virtual inherit "/lib/services/due-work/offline-snapshot.c";
virtual inherit "/lib/services/due-work/runner.c";

/////////////////////////////////////////////////////////////////////////////
public nomask void create()
{
    start();
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping processDueWorkSnapshotForTesting(mapping snapshot,
    int worldMinute)
{
    mapping ret = ([ "success": 0, "changed": 0, "processed": 0 ]);
    object caller = previous_object();
    int testCaller = objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0;

    if (member(inherit_list(this_object()),
        "/secure/simulated-efuns/testing.c") > -1 ||
        testCaller)
    {
        ret = processSnapshot(snapshot, worldMinute);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping processRecurringLocalMarketOrdersForTesting(
    mapping snapshot, object *ports, int now, object access)
{
    mapping ret = ([ "changed": 0, "processed": 0,
        "atomic committed": 0, "needs save": 0 ]);
    object caller = previous_object();
    int testCaller = objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0;

    if ((member(inherit_list(this_object()),
            "/secure/simulated-efuns/testing.c") > -1 || testCaller) &&
        mappingp(snapshot) && pointerp(ports) && objectp(access) &&
        intp(now) && now > 0)
    {
        ret = processOfflineRecurringLocalMarketOrders(snapshot, ports,
            access, now);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int saveDueWorkSnapshotForTesting(string player,
    mapping snapshot)
{
    int ret = 0;
    object caller = previous_object();
    int testCaller = objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0;
    if (member(inherit_list(this_object()),
        "/secure/simulated-efuns/testing.c") > -1 ||
        testCaller)
    {
        ret = getDueWorkDataAccess()->
            saveRuntimeDomainSnapshotForDueWork(player, snapshot);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mixed *getDueWorkBatchForTesting(int afterPlayerId,
    int batchSize)
{
    mixed *ret = ({});
    object caller = previous_object();
    int testCaller = objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0;
    if (member(inherit_list(this_object()),
        "/secure/simulated-efuns/testing.c") > -1 ||
        testCaller)
    {
        ret = getDueWorkDataAccess()->getRuntimeDomainDueWorkBatch(
            afterPlayerId, batchSize);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void runDueWorkBatchForTesting(string *onlineNames)
{
    object caller = previous_object();
    int testCaller = objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0;
    if (member(inherit_list(this_object()),
        "/secure/simulated-efuns/testing.c") > -1 ||
        testCaller)
    {
        resetAndProcessDueWorkBatchForTesting(onlineNames);
    }
}
