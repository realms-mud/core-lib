//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

#define RAIDER_ENCLAVE_STATE_ID "npc-enclave-state:raider-frontier"
#define RAIDER_ENCLAVE_PARTICIPANT "npc:raider-frontier"
#define RAIDER_ENCLAVE_HOLDING "npc-enclave:raider-frontier"

private nosave object enclaveDataAccess;

/////////////////////////////////////////////////////////////////////////////
protected nomask object getEnclaveDataAccess()
{
    if (!objectp(enclaveDataAccess))
    {
        enclaveDataAccess =
            clone_object("/lib/modules/secure/dataAccess.c");
    }
    return enclaveDataAccess;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping defaultRaiderEnclaveState()
{
    return ([
        "type": "npc enclave state",
        "enclave": "raider-frontier",
        "region": "/areas/raider-enclave/region.c",
        "defenders": 24,
        "enemy force": 24,
        "breached": 0,
        "active campaign": 0,
        "last campaign id": 0
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getNpcEnclaveState()
{
    mapping ret = 0;
    object dataAccess = getEnclaveDataAccess();
    mapping record = 0;
    mixed failure = catch(record =
        dataAccess->loadSharedCampaign(RAIDER_ENCLAVE_STATE_ID); nolog);

    if (!failure && !mappingp(record))
    {
        failure = catch(record = dataAccess->createSharedCampaign(
            RAIDER_ENCLAVE_STATE_ID, RAIDER_ENCLAVE_PARTICIPANT,
            RAIDER_ENCLAVE_HOLDING, defaultRaiderEnclaveState()); nolog);
        if (failure)
        {
            failure = catch(record =
                dataAccess->loadSharedCampaign(
                    RAIDER_ENCLAVE_STATE_ID); nolog);
        }
    }

    if (!failure && mappingp(record) &&
        record["participant"] == RAIDER_ENCLAVE_PARTICIPANT &&
        record["holding"] == RAIDER_ENCLAVE_HOLDING &&
        record["status"] == "active" &&
        mappingp(record["payload"]) &&
        record["payload"]["type"] == "npc enclave state" &&
        record["payload"]["enclave"] == "raider-frontier")
    {
        ret = record["payload"] + ([
            "revision": record["revision"]
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping reserveNpcEnclaveCampaign(string campaignId)
{
    mapping ret = 0;
    mapping state = getNpcEnclaveState();

    if (mappingp(state) && stringp(campaignId) &&
        sizeof(campaignId) && sizeof(campaignId) <= 160 &&
        state["defenders"] > 0 && state["enemy force"] > 0 &&
        !stringp(state["active campaign"]))
    {
        mapping payload = state + ([]);
        m_delete(payload, "revision");
        payload["active campaign"] = campaignId;
        mapping updated = 0;
        mixed failure = catch(updated =
            getEnclaveDataAccess()->compareAndSwapSharedCampaign(
                RAIDER_ENCLAVE_STATE_ID, state["revision"], "active",
                payload); nolog);
        if (!failure && mappingp(updated))
        {
            ret = updated["payload"] + ([
                "revision": updated["revision"]
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyRaiderEnclaveMap(int breached)
{
    int ret = 0;
    object gatehouse = 0;
    mixed failure = catch(gatehouse =
        load_object("/areas/raider-enclave/1x0.c"); nolog);

    if (!failure && objectp(gatehouse) &&
        function_exists("setEnclaveBreached", gatehouse))
    {
        failure = catch(gatehouse->setEnclaveBreached(breached); nolog);
        ret = !failure;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int settleNpcEnclaveCampaign(string campaignId,
    mapping result)
{
    int ret = 0;
    mapping state = getNpcEnclaveState();

    if (mappingp(state) && stringp(campaignId) && mappingp(result))
    {
        if (state["last campaign id"] == campaignId)
        {
            ret = applyRaiderEnclaveMap(state["breached"]);
        }
        else if (state["active campaign"] == campaignId)
        {
            mapping payload = state + ([]);
            m_delete(payload, "revision");
            if (result["success"])
            {
                payload["breached"] = 1;
                payload["defenders"] = max(({ 0,
                    state["defenders"] -
                    to_int(result["enemy casualties"]) }));
                payload["enemy force"] = max(({ 0,
                    state["enemy force"] -
                    to_int(result["enemy casualties"]) }));
            }
            payload["active campaign"] = 0;
            payload["last campaign id"] = campaignId;
            payload["last outcome"] = result + ([]);

            mapping updated = 0;
            mixed failure = catch(updated =
                getEnclaveDataAccess()->compareAndSwapSharedCampaign(
                    RAIDER_ENCLAVE_STATE_ID, state["revision"], "active",
                    payload); nolog);
            if (!failure && mappingp(updated))
            {
                ret = applyRaiderEnclaveMap(
                    updated["payload"]["breached"]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseNpcEnclaveCampaign(string campaignId)
{
    int ret = 0;
    mapping state = getNpcEnclaveState();

    if (mappingp(state) && state["active campaign"] == campaignId)
    {
        mapping payload = state + ([]);
        m_delete(payload, "revision");
        payload["active campaign"] = 0;

        mapping updated = 0;
        mixed failure = catch(updated =
            getEnclaveDataAccess()->compareAndSwapSharedCampaign(
                RAIDER_ENCLAVE_STATE_ID, state["revision"], "active",
                payload); nolog);
        ret = !failure && mappingp(updated);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int resetNpcEnclaveForTesting()
{
    int ret = 0;
    mapping state = getNpcEnclaveState();

    if (mappingp(state))
    {
        mapping payload = defaultRaiderEnclaveState();
        mapping updated = 0;
        mixed failure = catch(updated =
            getEnclaveDataAccess()->compareAndSwapSharedCampaign(
                RAIDER_ENCLAVE_STATE_ID, state["revision"], "active",
                payload); nolog);
        if (!failure && mappingp(updated))
        {
            ret = applyRaiderEnclaveMap(0);
        }
    }
    return ret;
}

