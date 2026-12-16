//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/modules/secure/dataServices/dataService.c";

#define SHARED_CAMPAIGN_MARKER "@shared-campaign-v1@"
#define SHARED_CAMPAIGN_MAX_PAYLOAD 1000000

private nosave int campaignEncodingFailed = 0;

/////////////////////////////////////////////////////////////////////////////
private nomask string encodeCampaignValue(mixed value)
{
    string ret = "";
    string payload = "";
    string type = "";

    if (mappingp(value))
    {
        type = "mapping";
        payload = sprintf("%d:", sizeof(value));
        foreach(mixed key in m_indices(value))
        {
            payload += encodeCampaignValue(key) +
                encodeCampaignValue(value[key]);
        }
    }
    else if (pointerp(value))
    {
        type = "array";
        payload = sprintf("%d:", sizeof(value));
        foreach(mixed item in value)
        {
            payload += encodeCampaignValue(item);
        }
    }
    else if (intp(value))
    {
        type = "integer";
        payload = sprintf("%d", value);
    }
    else if (floatp(value))
    {
        type = "float";
        payload = sprintf("%O", value);
    }
    else if (stringp(value))
    {
        type = "string";
        payload = value;
    }
    else
    {
        campaignEncodingFailed = 1;
    }

    ret = type + ":" + sprintf("%d:", sizeof(payload)) + payload;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignColonPosition(string data)
{
    int ret = -1;

    if (stringp(data))
    {
        for (int index = 0; index < sizeof(data) && ret < 0; index++)
        {
            if (data[index..index] == ":")
            {
                ret = index;
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping decodeCampaignValue(string data)
{
    mapping ret = ([ "valid": 0, "value": "", "length": 0 ]);

    if (stringp(data) && sizeof(data) > 2)
    {
        int separator = campaignColonPosition(data);
        if (separator > 1)
        {
            string type = data[0..(separator - 1)];
            int lengthOffset = separator + 1;
            int lengthSeparator =
                campaignColonPosition(data[lengthOffset..]);

            if (lengthSeparator > 0)
            {
                string lengthText = data[lengthOffset..
                    (lengthOffset + lengthSeparator - 1)];
                int payloadOffset = lengthOffset + lengthSeparator + 1;
                int payloadLength = to_int(lengthText);

                if (sizeof(regexp(({ lengthText }), "^[0-9]+$")) &&
                    payloadLength >= 0 && payloadOffset <= sizeof(data) &&
                    payloadLength <= sizeof(data) - payloadOffset &&
                    member(({ "string", "mapping", "array", "integer",
                        "float" }), type) >= 0)
                {
                    int valid = 1;
                    int totalLength = payloadOffset + payloadLength;
                    string payload = payloadLength ?
                        data[payloadOffset..(totalLength - 1)] : "";
                    mixed value = payload;

                    if (type == "integer")
                    {
                        value = to_int(payload);
                        valid = sprintf("%d", value) == payload;
                    }
                    else if (type == "float")
                    {
                        value = to_float(payload);
                        valid = sprintf("%O", value) == payload;
                    }
                    else if (type == "array" || type == "mapping")
                    {
                        int countSeparator =
                            campaignColonPosition(payload);
                        valid = 0;

                        if (countSeparator > 0 &&
                            sizeof(regexp(({ payload[0..
                                (countSeparator - 1)] }), "^[0-9]+$")))
                        {
                            int count = to_int(payload[0..
                                (countSeparator - 1)]);
                            int offset = countSeparator + 1;
                            valid = 1;
                            value = type == "array" ? ({ }) : ([]);

                            for (int index = 0; index < count && valid;
                                index++)
                            {
                                mapping key = decodeCampaignValue(
                                    offset < sizeof(payload) ?
                                        payload[offset..] : "");
                                valid = key["length"] > 0;
                                offset += key["length"];

                                if (valid && type == "array")
                                {
                                    value += ({ key["value"] });
                                }
                                else if (valid)
                                {
                                    mapping entry = decodeCampaignValue(
                                        offset < sizeof(payload) ?
                                            payload[offset..] : "");
                                    valid = entry["length"] > 0;
                                    offset += entry["length"];
                                    if (valid)
                                    {
                                        value[key["value"]] = entry["value"];
                                    }
                                }
                            }
                            valid = valid && offset == sizeof(payload);
                        }
                    }

                    if (valid)
                    {
                        ret = ([
                            "valid": 1,
                            "value": value,
                            "length": totalLength
                        ]);
                    }
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string serializeCampaignPayload(mapping payload)
{
    string ret = "";

    campaignEncodingFailed = 0;
    string encoded = encodeCampaignValue(payload);
    if (!campaignEncodingFailed &&
        sizeof(SHARED_CAMPAIGN_MARKER) + sizeof(encoded) <=
            SHARED_CAMPAIGN_MAX_PAYLOAD)
    {
        ret = SHARED_CAMPAIGN_MARKER + encoded;
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping deserializeCampaignPayload(string data)
{
    mapping ret = 0;

    if (stringp(data) &&
        sizeof(data) > sizeof(SHARED_CAMPAIGN_MARKER) &&
        sizeof(data) <= SHARED_CAMPAIGN_MAX_PAYLOAD &&
        data[0..(sizeof(SHARED_CAMPAIGN_MARKER) - 1)] ==
            SHARED_CAMPAIGN_MARKER)
    {
        mapping decoded = decodeCampaignValue(
            data[sizeof(SHARED_CAMPAIGN_MARKER)..]);

        if (decoded["valid"] &&
            decoded["length"] ==
                sizeof(data) - sizeof(SHARED_CAMPAIGN_MARKER) &&
            mappingp(decoded["value"]))
        {
            ret = decoded["value"];
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping campaignFromRow(mixed row)
{
    mapping ret = 0;

    if (pointerp(row) && sizeof(row) >= 8 && stringp(row[0]) &&
        stringp(row[1]) && stringp(row[2]) && stringp(row[3]) &&
        stringp(row[5]))
    {
        mapping payload = deserializeCampaignPayload(
            convertString(row[5]));
        if (mappingp(payload))
        {
            ret = ([
                "id": convertString(row[0]),
                "participant": convertString(row[1]),
                "holding": convertString(row[2]),
                "status": convertString(row[3]),
                "revision": to_int(row[4]),
                "payload": payload,
                "created at": convertString(row[6]),
                "updated at": convertString(row[7])
            ]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping executeCampaignProcedure(string query,
    string campaignId, int requireResult)
{
    mapping ret = 0;
    int handle = connect();
    mixed result = 0;
    mixed failure = 0;

    if (!handle || db_error(handle))
    {
        failure = db_error(handle);
        if (!failure)
        {
            failure = "Could not connect to the campaign database";
        }
    }
    else
    {
        failure = catch(db_exec(handle, query); nolog);
        if (!failure && db_error(handle))
        {
            failure = db_error(handle);
        }
        if (!failure)
        {
            failure = catch(result = db_fetch(handle); nolog);
            if (!failure && db_error(handle))
            {
                failure = db_error(handle);
            }
        }
        if (!failure && requireResult && !result)
        {
            failure = "Campaign procedure returned no record";
        }
        if (!failure && result)
        {
            ret = campaignFromRow(result);
            if (!mappingp(ret))
            {
                failure = "Campaign procedure returned an invalid record";
            }
        }
    }

    if (handle)
    {
        disconnect(handle);
    }

    if (failure)
    {
        raise_error(sprintf("Campaign operation failed for %s: %O\n",
            campaignId, failure));
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping createSharedCampaign(string campaignId,
    string participantIdentity, string holdingIdentity, mapping payload)
{
    mapping ret = 0;

    if (!stringp(campaignId) || !sizeof(campaignId) ||
        sizeof(campaignId) > 160 || !stringp(participantIdentity) ||
        !sizeof(participantIdentity) || sizeof(participantIdentity) > 256 ||
        !stringp(holdingIdentity) || !sizeof(holdingIdentity) ||
        sizeof(holdingIdentity) > 256 || !mappingp(payload))
    {
        raise_error("Invalid shared campaign create request.\n");
    }
    else
    {
        string serialized = serializeCampaignPayload(payload);
        if (serialized == "")
        {
            raise_error("Shared campaign payload is not serializable.\n");
        }
        else
        {
            string query = "call createSharedCampaign('" +
                sanitizeString(campaignId) + "','" +
                sanitizeString(participantIdentity) + "','" +
                sanitizeString(holdingIdentity) + "','" +
                sanitizeString(serialized) + "');";
            ret = executeCampaignProcedure(query, campaignId, 1);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping loadSharedCampaign(string campaignId)
{
    mapping ret = 0;

    if (!stringp(campaignId) || !sizeof(campaignId) ||
        sizeof(campaignId) > 160)
    {
        raise_error("Invalid shared campaign ID.\n");
    }
    else
    {
        string query = sprintf("call loadSharedCampaign('%s');",
            sanitizeString(campaignId));
        ret = executeCampaignProcedure(query, campaignId, 0);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping compareAndSwapSharedCampaign(string campaignId,
    int expectedRevision, string campaignStatus, mapping payload)
{
    mapping ret = 0;

    if (!stringp(campaignId) || !sizeof(campaignId) ||
        sizeof(campaignId) > 160 || expectedRevision < 0 ||
        member(({ "active", "completed", "failed", "cancelled" }),
            campaignStatus) < 0 || !mappingp(payload))
    {
        raise_error("Invalid shared campaign update request.\n");
    }
    else
    {
        string serialized = serializeCampaignPayload(payload);
        if (serialized == "")
        {
            raise_error("Shared campaign payload is not serializable.\n");
        }
        else
        {
            string query = "call compareAndSwapSharedCampaign('" +
                sanitizeString(campaignId) + "'," +
                sprintf("%d", expectedRevision) + ",'" +
                sanitizeString(campaignStatus) + "','" +
                sanitizeString(serialized) + "');";
            ret = executeCampaignProcedure(query, campaignId, 1);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping completeSharedCampaignWithRuntimeDomainSnapshot(
    string campaignId, int expectedCampaignRevision, string playerName,
    int expectedDomainRevision, string snapshot, mapping payload)
{
    mapping ret = 0;

    if (!stringp(campaignId) || !sizeof(campaignId) ||
        sizeof(campaignId) > 160 || expectedCampaignRevision < 0 ||
        !stringp(playerName) || !sizeof(playerName) ||
        sizeof(playerName) > 40 || expectedDomainRevision < 0 ||
        !stringp(snapshot) || !sizeof(snapshot) || !mappingp(payload))
    {
        raise_error("Invalid atomic campaign completion request.\n");
    }
    else
    {
        string serialized = serializeCampaignPayload(payload);
        if (serialized == "")
        {
            raise_error("Shared campaign payload is not serializable.\n");
        }
        else
        {
            string query = sprintf("call "
                "completeSharedCampaignWithRuntimeDomainSnapshot('%s',"
                "%d,'%s','@runtime-domain-state@','%s',%d,'%s');",
                sanitizeString(campaignId), expectedCampaignRevision,
                sanitizeString(playerName), sanitizeString(snapshot),
                expectedDomainRevision, sanitizeString(serialized));
            ret = executeCampaignProcedure(query, campaignId, 1);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping advanceSharedCampaignWithRuntimeDomainSnapshot(
    string campaignId, int expectedCampaignRevision, string playerName,
    int expectedDomainRevision, string snapshot, mapping payload)
{
    mapping ret = 0;

    if (!stringp(campaignId) || !sizeof(campaignId) ||
        sizeof(campaignId) > 160 || expectedCampaignRevision < 0 ||
        !stringp(playerName) || !sizeof(playerName) ||
        sizeof(playerName) > 40 || expectedDomainRevision < 0 ||
        !stringp(snapshot) || !sizeof(snapshot) || !mappingp(payload))
    {
        raise_error("Invalid atomic campaign round advancement request.\n");
    }
    else
    {
        string serialized = serializeCampaignPayload(payload);
        if (serialized == "")
        {
            raise_error("Shared campaign payload is not serializable.\n");
        }
        else
        {
            string query = sprintf("call "
                "advanceSharedCampaignWithRuntimeDomainSnapshot('%s',"
                "%d,'%s','@runtime-domain-state@','%s',%d,'%s');",
                sanitizeString(campaignId), expectedCampaignRevision,
                sanitizeString(playerName), sanitizeString(snapshot),
                expectedDomainRevision, sanitizeString(serialized));
            ret = executeCampaignProcedure(query, campaignId, 1);
        }
    }

    return ret;
}
