//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/due-work/offline-snapshot.c";
virtual inherit "/lib/services/due-work/market-schedules.c";
virtual inherit
    "/lib/services/due-work/offline-local-market-orders.c";

#define OWNER_BATCH_SIZE 64
#define OWNER_OFFLINE_GRACE 60
#define RUN_INTERVAL 5

private nosave object dataAccess;
private nosave mapping recentlyOnline = ([]);
private nosave mapping onlineOwners = ([]);
private nosave int cursor = 0;
private nosave int startedAt = 0;
private nosave int runnerStarted = 0;

/////////////////////////////////////////////////////////////////////////////
protected nomask object getDueWorkDataAccess()
{
    if (!objectp(dataAccess))
    {
        dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    }
    return dataAccess;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void refreshOnlineOwners()
{
    onlineOwners = ([]);
    foreach (object user in users())
    {
        if (objectp(user) && interactive(user) &&
            function_exists("Name", user))
        {
            string name = user->Name();
            if (stringp(name) && sizeof(name))
            {
                string key = lower_case(name);
                recentlyOnline[key] = time();
                onlineOwners[key] = 1;
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int ownerIsSafeToProcessOffline(string name)
{
    int ret = 0;
    string key = stringp(name) ? lower_case(name) : "";

    if (sizeof(key) && !member(onlineOwners, key))
    {
        int lastSeen = member(recentlyOnline, key) ?
            recentlyOnline[key] : startedAt;
        if (time() - lastSeen >= OWNER_OFFLINE_GRACE)
        {
            ret = 1;
            m_delete(recentlyOnline, key);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void logRunnerFailure(string message)
{
    object logger = getService("log");
    if (objectp(logger) && stringp(message) && sizeof(message))
    {
        catch(logger->log("DBERROR", sprintf(
            "Due-work runner: %s (%s)\n", message, ctime(time()))); nolog);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveOwnerSnapshot(string name, mapping data,
    object access)
{
    int saved = 0;
    mixed saveError = catch(
        saved = access->saveRuntimeDomainSnapshotForDueWork(name, data);
        nolog);

    if (saveError || !saved)
    {
        logRunnerFailure(sprintf(
            "Could not commit due work for %s: %O", name,
            saveError ? saveError :
                "revision conflict or database save failure"));
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping stageOwnerSnapshot(mapping owner, int worldMinute,
    object access)
{
    mapping ret = processSnapshot(owner, worldMinute);
    if (ret["success"])
    {
        mapping company = mappingp(ret["data"]["trader"]) &&
            mappingp(ret["data"]["trader"]["company"]) ?
            ret["data"]["trader"]["company"] : ([]);
        mapping orders = mappingp(company["recurring local market orders"]) ?
            company["recurring local market orders"] : ([]);
        object trading = sizeof(orders) ? getService("trading") : 0;
        object *ports = objectp(trading) ?
            trading->getAvailablePorts() : ({});
        mapping marketOrders = processOfflineRecurringLocalMarketOrders(
            ret["data"], ports, access, time());
        ret["processed"] += marketOrders["processed"];
        ret["changed"] ||= marketOrders["changed"];
        ret["needs save"] = marketOrders["atomic committed"] ?
            marketOrders["needs save"] : ret["changed"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void processOwnerSnapshot(string name, mapping owner,
    object access)
{
    object calendar = getService("environment");
    int worldMinute = objectp(calendar) ? calendar->worldMinute() : -1;
    mapping result = ([]);
    mixed processError = 0;

    if (worldMinute >= 0)
    {
        processError = catch(result = stageOwnerSnapshot(owner,
            worldMinute, access);
            nolog);
    }
    else
    {
        result = ([ "success": 0, "error": "World clock unavailable." ]);
    }

    if (processError)
    {
        logRunnerFailure(sprintf("Could not stage due work for %s: %O",
            name, processError));
    }
    else if (!result["success"])
    {
        logRunnerFailure(sprintf("%s: %s", name, result["error"]));
    }
    else if (result["changed"] && result["needs save"])
    {
        saveOwnerSnapshot(name, result["data"], access);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void processOwner(mapping owner, object access)
{
    string name = owner["name"];
    cursor = owner["player id"];

    if (member(owner, "due work load error"))
    {
        logRunnerFailure(sprintf("Could not load snapshot for %s: %s",
            name, owner["due work load error"]));
    }
    else if (ownerIsSafeToProcessOffline(name))
    {
        processOwnerSnapshot(name, owner, access);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void processOwnerBatch()
{
    mixed errors = 0;
    mixed *batch = ({});
    object access = getDueWorkDataAccess();

    errors = catch(batch = access->getRuntimeDomainDueWorkBatch(cursor,
        OWNER_BATCH_SIZE); nolog);
    if (errors)
    {
        logRunnerFailure(sprintf("Could not load due-work batch: %O",
            errors));
    }
    else if (pointerp(batch) && sizeof(batch))
    {
        foreach (mapping owner in batch)
        {
            processOwner(owner, access);
        }
    }
    else
    {
        cursor = 0;
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void resetAndProcessDueWorkBatchForTesting(
    string *onlineNames)
{
    int savedCursor = cursor;
    int savedStartedAt = startedAt;
    mapping savedRecentlyOnline = recentlyOnline;
    mapping savedOnlineOwners = onlineOwners;

    cursor = 0;
    startedAt = time() - OWNER_OFFLINE_GRACE - 1;
    recentlyOnline = ([]);
    onlineOwners = ([]);

    if (pointerp(onlineNames))
    {
        foreach (string name in onlineNames)
        {
            if (stringp(name) && sizeof(name))
            {
                onlineOwners[lower_case(name)] = 1;
            }
        }
    }

    processOwnerBatch();
    cursor = savedCursor;
    startedAt = savedStartedAt;
    recentlyOnline = savedRecentlyOnline;
    onlineOwners = savedOnlineOwners;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void runDueWorkBatch()
{
    if (runnerStarted)
    {
        refreshOnlineOwners();
        getService("domain")->processExpiredPvpCampaignsForOnlineOwners();
        processLocalMarketSchedules(time());
        processOwnerBatch();
        call_out("runDueWorkBatch", RUN_INTERVAL);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void start()
{
    if (!runnerStarted)
    {
        runnerStarted = 1;
        startedAt = time();
        call_out("runDueWorkBatch", RUN_INTERVAL);
    }
}
