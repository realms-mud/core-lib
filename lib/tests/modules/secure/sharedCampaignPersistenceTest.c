//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

#define TEST_SHARED_CAMPAIGN_MAX_PAYLOAD 1000000

object Database;
object DataAccess;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    setRestoreCaller(this_object());
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    validateTestDatabase();
    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(DataAccess))
    {
        destruct(DataAccess);
    }
    if (objectp(Database))
    {
        destruct(Database);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask string newCampaignId()
{
    return sprintf("test-shared-campaign-%d-%d", time(), random(1000000));
}

/////////////////////////////////////////////////////////////////////////////
private nomask string repeatCampaignValue(int length)
{
    string ret = "x";

    while (sizeof(ret) < length)
    {
        ret += ret;
    }
    if (sizeof(ret) > length)
    {
        ret = ret[0..(length - 1)];
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int serializedCampaignPayloadSize(int valueLength)
{
    string valueHeader = sprintf("string:%d:", valueLength);
    int mappingPayloadLength = sizeof("1:") + sizeof("string:4:data") +
        sizeof(valueHeader) + valueLength;
    string mappingHeader = sprintf("mapping:%d:", mappingPayloadLength);

    return sizeof("@shared-campaign-v1@") + sizeof(mappingHeader) +
        mappingPayloadLength;
}

/////////////////////////////////////////////////////////////////////////////
void CreateAndLoadSharedCampaign()
{
    string campaignId = newCampaignId();
    mapping payload = ([
        "round": 1,
        "orders": ([ "north keep": "advance" ]),
        "participants": ({ "player:gorthaur", "domain:argalach" })
    ]);

    mapping created = DataAccess->createSharedCampaign(campaignId,
        "player:gorthaur", "domain:argalach", payload);
    mapping loaded = DataAccess->loadSharedCampaign(campaignId);

    ExpectEq(campaignId, created["id"]);
    ExpectEq("player:gorthaur", loaded["participant"]);
    ExpectEq("domain:argalach", loaded["holding"]);
    ExpectEq("active", loaded["status"]);
    ExpectEq(0, loaded["revision"]);
    ExpectEq(payload, loaded["payload"]);
}

/////////////////////////////////////////////////////////////////////////////
void DuplicateCampaignCreateIsRejected()
{
    string campaignId = newCampaignId();
    mapping payload = ([ "round": 1 ]);

    DataAccess->createSharedCampaign(campaignId, "player:gorthaur",
        "domain:argalach", payload);
    ExpectTrue(stringp(catch(DataAccess->createSharedCampaign(campaignId,
        "player:other", "domain:other", ([ "round": 2 ])); nolog)));

    mapping loaded = DataAccess->loadSharedCampaign(campaignId);
    ExpectEq("player:gorthaur", loaded["participant"]);
    ExpectEq(payload, loaded["payload"]);
}

/////////////////////////////////////////////////////////////////////////////
void CompareAndSwapRejectsStaleRevision()
{
    string campaignId = newCampaignId();
    mapping payload = ([ "round": 1 ]);

    DataAccess->createSharedCampaign(campaignId, "player:gorthaur",
        "domain:argalach", payload);
    mapping updated = DataAccess->compareAndSwapSharedCampaign(campaignId,
        0, "completed", ([ "round": 1, "result": "won" ]));

    ExpectEq(1, updated["revision"]);
    ExpectTrue(stringp(catch(DataAccess->compareAndSwapSharedCampaign(
        campaignId, 0, "completed", ([ "round": 1 ])); nolog)));
}

/////////////////////////////////////////////////////////////////////////////
void CompareAndSwapRejectsInvalidStatusTransition()
{
    string campaignId = newCampaignId();
    DataAccess->createSharedCampaign(campaignId, "player:gorthaur",
        "domain:argalach", ([ "round": 1 ]));
    DataAccess->compareAndSwapSharedCampaign(campaignId, 0, "completed",
        ([ "round": 1, "result": "won" ]));

    ExpectTrue(stringp(catch(DataAccess->compareAndSwapSharedCampaign(
        campaignId, 1, "active", ([ "round": 2 ])); nolog)));
}

/////////////////////////////////////////////////////////////////////////////
void SharedCampaignPayloadSurvivesServiceRecreation()
{
    string campaignId = newCampaignId();
    mapping payload = ([
        "round": 3,
        "orders": ([ "unit:1": "guard", "unit:2": "retreat" ]),
        "outcome": ([ "casualties": 2, "retreated": ({ "unit:2" }) ])
    ]);

    DataAccess->createSharedCampaign(campaignId, "player:gorthaur",
        "domain:argalach", payload);
    destruct(DataAccess);
    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");

    mapping loaded = DataAccess->loadSharedCampaign(campaignId);
    ExpectEq(payload, loaded["payload"]);
    ExpectEq(0, loaded["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void MaximumCampaignPayloadRoundTripsAndOversizeIsRejected()
{
    int valueLength = 999900;
    while (serializedCampaignPayloadSize(valueLength) <
        TEST_SHARED_CAMPAIGN_MAX_PAYLOAD)
    {
        valueLength++;
    }

    ExpectEq(TEST_SHARED_CAMPAIGN_MAX_PAYLOAD,
        serializedCampaignPayloadSize(valueLength));

    string campaignId = newCampaignId();
    mapping payload = ([ "data": repeatCampaignValue(valueLength) ]);
    DataAccess->createSharedCampaign(campaignId, "player:gorthaur",
        "domain:argalach", payload);
    mapping loaded = DataAccess->loadSharedCampaign(campaignId);
    ExpectEq(valueLength, sizeof(loaded["payload"]["data"]));

    ExpectTrue(stringp(catch(DataAccess->createSharedCampaign(
        newCampaignId(), "player:gorthaur", "domain:argalach",
        ([ "data": repeatCampaignValue(valueLength + 1) ])); nolog)));
}
