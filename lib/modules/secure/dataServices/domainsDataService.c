//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/modules/secure/dataServices/dataService.c";

#define DOMAIN_SNAPSHOT_FILE "@runtime-domain-state@"
#define DOMAIN_SNAPSHOT_MARKER "@runtime-domain-snapshot-v1@"

private nosave int domainSnapshotEncodingFailed = 0;

/////////////////////////////////////////////////////////////////////////////
private nomask int domainSnapshotColonPosition(string data)
{
    int ret = -1;

    if (stringp(data))
    {
        for (int index = 0; index < sizeof(data) && (ret < 0); index++)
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
private nomask string encodeDomainSnapshotValue(mixed value)
{
    string payload = "";
    string type = "";

    if (mappingp(value))
    {
        type = "mapping";
        payload = sprintf("%d:", sizeof(value));

        foreach (mixed key in m_indices(value))
        {
            payload += encodeDomainSnapshotValue(key) +
                encodeDomainSnapshotValue(value[key]);
        }
    }
    else if (pointerp(value))
    {
        type = "array";
        payload = sprintf("%d:", sizeof(value));

        foreach (mixed entry in value)
        {
            payload += encodeDomainSnapshotValue(entry);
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
        domainSnapshotEncodingFailed = 1;
    }

    return sprintf("%s:%d:%s", type, sizeof(payload), payload);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping decodeDomainSnapshotValue(string data)
{
    mapping ret = ([ "valid": 0, "value": "", "length": 0 ]);

    if (stringp(data) && sizeof(data) > 2)
    {
        int separator = domainSnapshotColonPosition(data);
        if (separator > 1)
        {
            string type = data[0..(separator - 1)];
            string lengthText = "";
            int payloadOffset = separator + 1;
            int lengthSeparator =
                domainSnapshotColonPosition(data[payloadOffset..]);
            if (lengthSeparator > 0)
            {
                lengthText = data[payloadOffset..
                    (payloadOffset + lengthSeparator - 1)];
                payloadOffset += lengthSeparator + 1;
            }

            int payloadLength = to_int(lengthText);
            if (sizeof(regexp(({ lengthText }), "^[0-9]+$")) &&
                payloadLength >= 0 && payloadOffset <= sizeof(data) &&
                payloadLength <= sizeof(data) - payloadOffset &&
                member(({ "string", "mapping", "array", "integer",
                    "float" }), type) >= 0)
            {
                int totalLength = payloadOffset + payloadLength;
                string payload = payloadLength ?
                    data[payloadOffset..(totalLength - 1)] : "";
                mixed value = payload;
                int valid = 1;

                if (type == "integer")
                {
                    value = to_int(payload);
                    valid = (sprintf("%d", value) == payload);
                }
                else if (type == "float")
                {
                    value = to_float(payload);
                    valid = (sprintf("%O", value) == payload);
                }
                else if ((type == "array") || (type == "mapping"))
                {
                    int countSeparator =
                        domainSnapshotColonPosition(payload);
                    valid = 0;

                    if (countSeparator > 0 &&
                        sizeof(regexp(({ payload[0..
                            (countSeparator - 1)] }), "^[0-9]+$")))
                    {
                        int count = to_int(payload[0..(countSeparator - 1)]);
                        int offset = countSeparator + 1;
                        valid = count >= 0;
                        value = (type == "array") ? ({ }) : ([]);

                        for (int index = 0; index < count && valid; index++)
                        {
                            mapping child = decodeDomainSnapshotValue(
                                offset < sizeof(payload) ?
                                    payload[offset..] : "");
                            valid = child["length"] > 0;
                            offset += child["length"];

                            if (valid && type == "array")
                            {
                                value += ({ child["value"] });
                            }
                            else if (valid)
                            {
                                mapping entry = decodeDomainSnapshotValue(
                                    offset < sizeof(payload) ?
                                        payload[offset..] : "");
                                valid = entry["length"] > 0;
                                offset += entry["length"];
                                if (valid)
                                {
                                    value[child["value"]] = entry["value"];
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

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string serializeRuntimeDomainSnapshot(mapping playerData)
{
    string ret = "";

    domainSnapshotEncodingFailed = 0;
    string payload = encodeDomainSnapshotValue(([
        "version": 2,
        "holdings": playerData["holdings"],
        "henchmen": playerData["henchmen"],
        "trader": mappingp(playerData["trader"]) ?
            playerData["trader"] : ([])
    ]));

    if (!domainSnapshotEncodingFailed)
    {
        ret = DOMAIN_SNAPSHOT_MARKER + payload;
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping deserializeRuntimeDomainSnapshot(string data)
{
    mapping ret = 0;

    if (stringp(data) && sizeof(data) > sizeof(DOMAIN_SNAPSHOT_MARKER) &&
        data[0..(sizeof(DOMAIN_SNAPSHOT_MARKER) - 1)] ==
            DOMAIN_SNAPSHOT_MARKER)
    {
        mapping decoded = decodeDomainSnapshotValue(
            data[sizeof(DOMAIN_SNAPSHOT_MARKER)..]);

        if (decoded["valid"] &&
            decoded["length"] ==
                sizeof(data) - sizeof(DOMAIN_SNAPSHOT_MARKER) &&
            mappingp(decoded["value"]) &&
            member(({ 1, 2 }), decoded["value"]["version"]) >= 0 &&
            mappingp(decoded["value"]["holdings"]) &&
            mappingp(decoded["value"]["henchmen"]) &&
            ((decoded["value"]["version"] == 1) ||
                mappingp(decoded["value"]["trader"])))
        {
            ret = ([
                "holdings": decoded["value"]["holdings"],
                "henchmen": decoded["value"]["henchmen"],
                "trader": decoded["value"]["version"] == 1 ?
                    ([]) : decoded["value"]["trader"]
            ]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveRuntimeDomainSnapshot(int dbHandle, string player,
    mapping playerData)
{
    string serialized = serializeRuntimeDomainSnapshot(playerData);

    if (serialized == "")
    {
        raise_error(sprintf("Runtime domain snapshot for %s contains an "
            "unsupported value; no domain data was persisted.\n", player));
    }
    else
    {
        int expectedRevision = member(playerData,
            "runtime domain revision") ?
            to_int(playerData["runtime domain revision"]) : -1;

        if (expectedRevision < 0)
        {
            string query = sprintf("select revision "
                "from runtimeDomainSnapshotRevisions "
                "inner join players on players.id = "
                "runtimeDomainSnapshotRevisions.playerId "
                "where lower(players.name) = lower('%s');",
                sanitizeString(player));
            db_exec(dbHandle, query);
            mixed revisionResult = db_fetch(dbHandle);

            if (db_error(dbHandle))
            {
                raise_error(sprintf("Could not read runtime domain "
                    "revision for %s: %s\n", player, db_error(dbHandle)));
            }
            expectedRevision = revisionResult ?
                to_int(revisionResult[0]) : 0;
        }

        string query = sprintf("call saveRevisionedRuntimeDomainSnapshot"
            "('%s','%s','%s',%d);",
            sanitizeString(player), DOMAIN_SNAPSHOT_FILE,
            sanitizeString(serialized), expectedRevision);
        db_exec(dbHandle, query);
        db_fetch(dbHandle);

        if (db_error(dbHandle))
        {
            raise_error(sprintf("Could not save runtime domain snapshot for "
                "%s: %s\n", player, db_error(dbHandle)));
        }
        else
        {
            query = sprintf("select revision "
                "from runtimeDomainSnapshotRevisions "
                "inner join players on players.id = "
                "runtimeDomainSnapshotRevisions.playerId "
                "where lower(players.name) = lower('%s');",
                sanitizeString(player));
            db_exec(dbHandle, query);
            mixed revisionResult = db_fetch(dbHandle);

            if (db_error(dbHandle) || !revisionResult ||
                sizeof(revisionResult) < 1 ||
                to_int(revisionResult[0]) < expectedRevision)
            {
                raise_error(sprintf("Could not verify runtime domain "
                    "snapshot revision for %s: %s\n", player,
                    db_error(dbHandle) ? db_error(dbHandle) :
                    "unexpected revision"));
            }
            playerData["runtime domain revision"] =
                to_int(revisionResult[0]);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void saveDueWorkRuntimeDomainSnapshot(int dbHandle,
    string player, mapping playerData)
{
    saveRuntimeDomainSnapshot(dbHandle, player, playerData);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void saveResourceSiteRuntimeDomainSnapshot(int dbHandle,
    string player, mapping playerData)
{
    saveRuntimeDomainSnapshot(dbHandle, player, playerData);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int claimRuntimeResourceSite(int dbHandle, string player,
    string siteIdentity, string resourceId, string holding,
    mapping playerData)
{
    int ret = 0;
    string serialized = serializeRuntimeDomainSnapshot(playerData);

    if (stringp(player) && sizeof(player) <= 40 &&
        stringp(siteIdentity) && sizeof(siteIdentity) <= 512 &&
        stringp(resourceId) && sizeof(resourceId) <= 128 &&
        stringp(holding) && sizeof(holding) <= 128 &&
        stringp(serialized) && sizeof(serialized) &&
        intp(playerData["runtime domain revision"]) &&
        playerData["runtime domain revision"] >= 0)
    {
        string query = sprintf("call claimRuntimeResourceSite('%s','%s',"
            "'%s',%d,'%s','%s','%s');",
            sanitizeString(player), DOMAIN_SNAPSHOT_FILE,
            sanitizeString(serialized),
            playerData["runtime domain revision"],
            sanitizeString(siteIdentity), sanitizeString(resourceId),
            sanitizeString(holding));
        db_exec(dbHandle, query);
        mixed result = db_fetch(dbHandle);

        if (db_error(dbHandle))
        {
            raise_error(sprintf("Could not claim resource site: %s\n",
                db_error(dbHandle)));
        }
        else if (result && sizeof(result) >= 2 && to_int(result[0]) == 1)
        {
            ret = 1;
            playerData["runtime domain revision"] = to_int(result[1]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string runtimeResourceSiteOwner(int dbHandle,
    string siteIdentity)
{
    string ret = 0;

    if (stringp(siteIdentity) && sizeof(siteIdentity) &&
        sizeof(siteIdentity) <= 512)
    {
        string query = sprintf("select players.name from "
            "runtimeResourceSiteClaims claims inner join players "
            "on players.id = claims.ownerPlayerId where "
            "claims.siteIdentity = '%s';", sanitizeString(siteIdentity));
        db_exec(dbHandle, query);
        mixed result = db_fetch(dbHandle);

        if (db_error(dbHandle))
        {
            raise_error(sprintf("Could not query resource site claim: %s\n",
                db_error(dbHandle)));
        }
        else if (result)
        {
            ret = convertString(result[0]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping getRuntimePlayerDomainData(string player,
    int dbHandle)
{
    mapping ret = ([ "holdings": ([]), "henchmen": ([]) ]);

    string query = sprintf("select npcs.data, "
        "COALESCE(revisions.revision, 0) from players "
        "left join npcs on npcs.playerid = players.id "
        "and npcs.fileName = '%s' "
        "left join runtimeDomainSnapshotRevisions revisions "
        "on revisions.playerId = players.id "
        "where lower(players.name) = lower('%s');",
        DOMAIN_SNAPSHOT_FILE,
        sanitizeString(player));

    db_exec(dbHandle, query);
    mixed result = db_fetch(dbHandle);

    if (db_error(dbHandle))
    {
        raise_error(sprintf("Could not load runtime domain snapshot for "
            "%s: %s\n", player, db_error(dbHandle)));
    }
    else if (result)
    {
        ret["runtime domain revision"] = to_int(result[1]);
        if (result[0])
        {
            string serialized = convertString(result[0]);
            mapping snapshot =
                deserializeRuntimeDomainSnapshot(serialized);

            if (mappingp(snapshot))
            {
                ret["holdings"] = snapshot["holdings"];
                ret["henchmen"] = snapshot["henchmen"];
                if (mappingp(snapshot["trader"]) &&
                    sizeof(snapshot["trader"]))
                {
                    ret["trader"] = snapshot["trader"];
                }
            }
            else
            {
                getService("log")->log("DBERROR", sprintf(
                    "%s: Invalid or unsupported runtime domain snapshot "
                    "for %s.", ctime(time()), player));
                raise_error(sprintf("Invalid or unsupported runtime domain "
                    "snapshot for %s.\n", player));
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getDomainList(string name, int dbHandle)
{
    mapping ret = ([]);

    string query = sprintf("select domains.* from domains "
        "inner join players on domains.playerId = players.id "
        "where players.name = '%s'", name);
    db_exec(dbHandle, query);

    mixed result;
    do
    {
        result = db_fetch(dbHandle);
        if (result)
        {
            ret[convertString(result[2])] = ([
                "id": to_int(result[0])
            ]);
        }
    } while (result);
    
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getHenchmanSkills(int henchmanId, int dbHandle)
{
    mapping ret = ([]);

    string query = sprintf("select * "
        "from `domainHenchmanSkills` "
        "where henchmanId = '%d'", henchmanId);

    db_exec(dbHandle, query);

    mixed result;
    do
    {
        result = db_fetch(dbHandle);
        if (result)
        {
            ret[convertString(result[2])] = to_int(result[3]);
        }
    } while (result);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *getHenchmanTraits(int henchmanId, int dbHandle)
{
    string *ret = ({});

    string query = sprintf("select * "
        "from `domainHenchmanTraits` "
        "where henchmanId = '%d'", henchmanId);

    db_exec(dbHandle, query);

    mixed result;
    do
    {
        result = db_fetch(dbHandle);
        if (result)
        {
            ret += ({ convertString(result[2]) });
        }
    } while (result);

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getHenchmen(int componentId, int dbHandle)
{
    mapping ret = ([]);

    string query = sprintf("select * "
        "from `domainHenchmen` "
        "left outer join `domainUnits` on "
        "`domainHenchmen`.`id` = `domainUnits`.`leaderId`"
        "where originatingLocationId = '%d'", componentId);

    db_exec(dbHandle, query);

    mixed result;
    do
    {
        result = db_fetch(dbHandle);

        if (result)
        {
            string key = sprintf("%d - %s",
                to_int(result[0]), convertString(result[3]));

            ret[key] = ([
                "id": to_int(result[0]),
                "originating location": to_int(result[1]),
                "current location": convertString(result[2]),
                "name": convertString(result[3]),
                "gender": to_int(result[4]),
                "race": convertString(result[5]),
                "age": to_int(result[6]),
                "activity": convertString(result[7]),
                "persona": convertString(result[8]),
                "level": to_int(result[9]),
                "experience": to_int(result[10]),
                "opinion": to_int(result[11]),
                "opinion type": convertString(result[12])
            ]);

            if (ret[key]["activity"] == "leading troops")
            {
                ret[key]["unit id"] = to_int(result[13]);

                if (!ret[key]["unit id"])
                {
                    m_delete(ret[key], "unit id");
                    ret[key]["activity"] = "idle";
                }
            }
        }
    } while (result);

    if (sizeof(ret))
    {
        foreach(string henchman in m_indices(ret))
        {
            ret[henchman]["skills"] =
                getHenchmanSkills(ret[henchman]["id"], dbHandle);
            ret[henchman]["traits"] =
                getHenchmanTraits(ret[henchman]["id"], dbHandle);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getUnits(int componentId, int dbHandle)
{
    mapping ret = ([]);

    string query = sprintf("select * "
        "from `domainUnits` "
        "where locationId = '%d'", componentId);

    db_exec(dbHandle, query);

    mixed result;
    do
    {
        result = db_fetch(dbHandle);
        if (result)
        {
            string key = sprintf("%d - %s",
                to_int(result[0]), convertString(result[2]));

            ret[key] = ([
                "id": to_int(result[0]),
                "type": convertString(result[1]),
                "name": convertString(result[2]),
                "morale": to_int(result[3]),
                "unit capacity": to_int(result[4]),
                "current unit size": to_int(result[5]),
                "movement": to_int(result[6]),
                "skill": to_int(result[7]),
                "current location": convertString(result[9]),
            ]);

            if (to_int(result[10]))
            {
                ret[key]["leader ID"] = to_int(result[10]);
            }
            if (to_int(result[11]))
            {
                ret[key]["led by owner"] = to_int(result[11]);
            }
        }
    } while (result);

    if (sizeof(ret))
    {
        foreach(string unit in m_indices(ret))
        {
            query = sprintf("select name "
                "from `domainUnitTraits` "
                "where unitId = '%d'", ret[unit]["id"]);

            db_exec(dbHandle, query);
            string *traits = ({});
            do
            {
                result = db_fetch(dbHandle);
                if (result)
                {
                    traits += ({ convertString(result[0]) });
                }
            } while (result);
            if (sizeof(traits))
            {
                ret[unit]["traits"] = traits;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getSectionDetails(int sectionId, int dbHandle)
{
    mapping ret = ([]);

    string query = sprintf("select * "
        "from `componentsView` "
        "where sectionId = '%d'", sectionId);

    db_exec(dbHandle, query);

    mixed result;
    do
    {
        result = db_fetch(dbHandle);
        if (result)
        {
            int componentId = to_int(result[1]);
            string key = convertString(result[2]);
            ret[key] = ([
                "name": convertString(result[3]),
                "maximum structure": to_int(result[4]),
                "current structure": to_int(result[5]),
                "time until repaired": to_int(result[6]),
                "materials": ([ ]),
                "henchmen": componentId,
                "units": componentId
            ]);

            if (result[7])
            {
                ret[key]["materials"]["metal"] = convertString(result[7]);
            }
            if (result[8])
            {
                ret[key]["materials"]["stone"] = convertString(result[8]);
            }
            if (result[9])
            {
                ret[key]["materials"]["textile"] = convertString(result[9]);
            }
            if (result[10])
            {
                ret[key]["materials"]["wood"] = convertString(result[10]);
            }
        }
    } while (result);

    if (sizeof(ret))
    {
        foreach(string component in m_indices(ret))
        {
            ret[component]["henchmen"] =
                getHenchmen(ret[component]["henchmen"], dbHandle);

            ret[component]["units"] =
                getUnits(ret[component]["units"], dbHandle);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getDomainDetails(int domainId, int dbHandle)
{
    mapping ret = ([]);

    string query = sprintf("select `domainSections`.`type` AS `sectionType`, "
        "`domainSections`.`name` AS `sectionName`, "
        "`domainSections`.`constructionStart` AS `constructionStart`, "
        "`domainSections`.`completionTime` AS `completionTime`, "
        "`domainSections`.`timeLeft` AS `timeLeft`, "
        "`domainSections`.`id` AS `sectionId` "
        "from `domainSections` "
        "where domainId = '%d'", domainId);

    db_exec(dbHandle, query);

    mixed result;
    do
    {
        result = db_fetch(dbHandle);
        if (result)
        {
            ret[convertString(result[0])] = ([
                "name": convertString(result[1]),
                "construction start": to_int(result[2]),
                "construction completion": to_int(result[3]),
                "construction time left": to_int(result[4]),
                "components": to_int(result[5])
            ]);
        }
    } while (result);

    if (sizeof(ret))
    {
        foreach(string section in m_indices(ret))
        {
            ret[section]["components"] =
                getSectionDetails(ret[section]["components"], dbHandle);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping getPlayerDomainData(string player, int dbHandle)
{
    mapping ret = getDomainList(player, dbHandle);

    if (sizeof(ret))
    {
        foreach(string key in m_indices(ret))
        {
            ret[key] = getDomainDetails(ret[key]["id"], dbHandle);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveUnitTraits(int dbHandle, int unitId,
    string *traits)
{
    string query;

    if (sizeof(traits))
    {
        query = sprintf("delete from domainUnitTraits "
            "where unitId = %d and name not in ('%s');",
            unitId, implode(traits, "','"));
    }
    else
    {
        query = sprintf("delete from domainUnitTraits where unitId = %d;",
            unitId);
    }

    db_exec(dbHandle, query);
    mixed result = db_fetch(dbHandle);

    if (sizeof(traits))
    {
        foreach(string trait in traits)
        {
            query = sprintf("call saveUnitTraits(%d,'%s');",
                unitId, sanitizeString(trait));

            db_exec(dbHandle, query);
            result = db_fetch(dbHandle);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveDomainUnits(int dbHandle, int componentId,
    mapping data)
{
    if (sizeof(data))
    {
        string *units = sort_array(m_indices(data), (: $1 > $2 :));
        foreach(string unit in units)
        {
            string query = sprintf("select saveDomainUnit(%d,'%s',"
                "'%s',%d,%d,%d,%d,%d,%d,%d,'%s');",
                componentId,
                sanitizeString(data[unit]["type"]),
                sanitizeString(data[unit]["name"]),
                data[unit]["morale"],
                data[unit]["unit capacity"],
                data[unit]["current unit size"],
                data[unit]["movement"],
                data[unit]["skill"],
                data[unit]["leader ID"],
                data[unit]["led by owner"],
                sanitizeString(data[unit]["current location"]));

            db_exec(dbHandle, query);
            mixed result = db_fetch(dbHandle);

            if (result)
            {
                saveUnitTraits(dbHandle, to_int(result[0]),
                    data[unit]["traits"]);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveHenchmanSkills(int dbHandle, int henchmanId,
    mapping data)
{
    string query;
    string *skills = m_indices(data);

    if (sizeof(skills))
    {
        query = sprintf("delete from domainHenchmanSkills "
            "where henchmanId = %d and name not in ('%s');",
            henchmanId, implode(skills, "','"));
    }
    else
    {
        query = sprintf("delete from domainHenchmanSkills "
            "where henchmanId = %d;", henchmanId);
    }

    db_exec(dbHandle, query);
    mixed result = db_fetch(dbHandle);

    foreach(string skill in skills)
    {
        query = sprintf("call saveHenchmanSkills(%d,'%s',%d);",
            henchmanId, sanitizeString(skill), data[skill]);

        db_exec(dbHandle, query);
        result = db_fetch(dbHandle);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveHenchmanTraits(int dbHandle, int henchmanId,
    string *traits)
{
    string query;

    if (sizeof(traits))
    {
        query = sprintf("delete from domainHenchmanTraits "
            "where henchmanId = %d and path not in ('%s');",
            henchmanId, implode(traits, "','"));
    }
    else
    {
        query = sprintf("delete from domainHenchmanTraits "
            "where henchmanId = %d;", henchmanId);
    }

    db_exec(dbHandle, query);
    mixed result = db_fetch(dbHandle);

    if (sizeof(traits))
    {
        foreach(string trait in traits)
        {
            query = sprintf("call saveHenchmanTraits(%d,'%s');",
                henchmanId, sanitizeString(trait));

            db_exec(dbHandle, query);
            result = db_fetch(dbHandle);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveDomainHenchmen(int dbHandle, int componentId,
    mapping data)
{
    if (!sizeof(data))
    {
        string query = sprintf("call removeDomainHenchmen(%d);", componentId);
        db_exec(dbHandle, query);
        mixed result = db_fetch(dbHandle);
    }
    else
    {
        string *henchmen = sort_array(m_indices(data), (: $1 > $2 :));
        foreach(string henchman in henchmen)
        {
            string query = sprintf("select saveDomainHenchman(%d,'%s',"
                "%d,'%s',%d,'%s','%s','%s',%d,%d,%d,'%s');",
                data[henchman]["originating location"],
                sanitizeString(data[henchman]["name"]),
                data[henchman]["gender"],
                sanitizeString(data[henchman]["race"]),
                data[henchman]["age"],
                sanitizeString(data[henchman]["current location"]),
                sanitizeString(data[henchman]["activity"]),
                sanitizeString(data[henchman]["persona"]),
                data[henchman]["level"],
                data[henchman]["experience"],
                data[henchman]["opinion"],
                sanitizeString(data[henchman]["opinion type"]));

            db_exec(dbHandle, query);
            mixed result = db_fetch(dbHandle);

            if (result)
            {
                saveHenchmanSkills(dbHandle, to_int(result[0]),
                    data[henchman]["skills"]);

                saveHenchmanTraits(dbHandle, to_int(result[0]),
                    data[henchman]["traits"]);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveDomainComponentMaterials(int dbHandle, int componentId,
    mapping data)
{
    if (sizeof(data))
    {
        string *materials = m_indices(data);
        foreach(string material in materials)
        {
            string query = sprintf("call saveDomainComponentMaterials"
                "(%d,'%s','%s');",
                componentId,
                sanitizeString(material),
                sanitizeString(data[material]));

            db_exec(dbHandle, query);
            mixed result = db_fetch(dbHandle);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveDomainComponents(int dbHandle, int sectionId,
    mapping data)
{
    if (sizeof(data))
    {
        string *components = m_indices(data);
        foreach(string component in components)
        {
            string query = sprintf("select saveDomainComponent(%d,'%s',"
                "'%s',%d,%d,%d);",
                sectionId,
                sanitizeString(component),
                sanitizeString(data[component]["name"]),
                data[component]["maximum structure"],
                data[component]["current structure"],
                data[component]["time until repaired"]);

            db_exec(dbHandle, query);
            mixed result = db_fetch(dbHandle);

            if (result)
            {
                saveDomainComponentMaterials(dbHandle, to_int(result[0]),
                    data[component]["materials"]);

                saveDomainHenchmen(dbHandle, to_int(result[0]),
                    data[component]["henchmen"]);

                saveDomainUnits(dbHandle, to_int(result[0]),
                    data[component]["units"]);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void saveDomainSections(int dbHandle, int domainId,
    mapping data)
{
    if (sizeof(data))
    {
        string *sections = m_indices(data);
        foreach(string section in sections)
        {
            string query = sprintf("select saveDomainSection(%d,'%s',"
                "'%s',%d,%d,%d);",
                domainId,
                sanitizeString(section),
                sanitizeString(data[section]["name"]),
                data[section]["construction start"],
                data[section]["construction completion"],
                data[section]["construction time left"]);

            db_exec(dbHandle, query);
            mixed result = db_fetch(dbHandle);

            if (result)
            {
                saveDomainComponents(dbHandle, to_int(result[0]),
                    data[section]["components"]);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void savePlayerDomainData(int dbHandle, string player, 
    mapping playerData)
{
    if (member(playerData, "holdings") || member(playerData, "henchmen") ||
        member(playerData, "trader"))
    {
        if (!mappingp(playerData["holdings"]) ||
            !mappingp(playerData["henchmen"]))
        {
            raise_error(sprintf("Runtime domain state for %s must include "
                "holdings and henchmen mappings when saving trading data.\n",
                player));
        }
        else
        {
            saveRuntimeDomainSnapshot(dbHandle, player, playerData);
        }
    }
    else if (member(playerData, "domains") &&
        mappingp(playerData["domains"]))
    {
        if (!sizeof(playerData["domains"]))
        {
            string query = sprintf("select id from players "
                "where name = '%s';", sanitizeString(player));

            db_exec(dbHandle, query);
            mixed result = db_fetch(dbHandle);

            if (result)
            {
                query = sprintf("call removeDomains(%d);",
                    to_int(result[0]));
                db_exec(dbHandle, query);
                result = db_fetch(dbHandle);
            }
        }
        else
        {
            string *domains = m_indices(playerData["domains"]);
            foreach(string domain in domains)
            {
                string query = sprintf("select savePlayerDomain('%s','%s');",
                    sanitizeString(player), sanitizeString(domain));

                db_exec(dbHandle, query);
                mixed result = db_fetch(dbHandle);

                if (result && result[0])
                {
                    saveDomainSections(dbHandle, to_int(result[0]),
                        playerData["domains"][domain]);
                }
            }
        }
    }
}
