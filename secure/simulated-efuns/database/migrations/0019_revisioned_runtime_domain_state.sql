-- Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
-- See the accompanying LICENSE file for details.
ALTER TABLE npcs MODIFY COLUMN data MEDIUMBLOB NOT NULL;
##
CREATE TABLE runtimeDomainSnapshotRevisions (
    playerId int(11) NOT NULL,
    revision bigint(20) NOT NULL DEFAULT 0,
    PRIMARY KEY (playerId),
    CONSTRAINT runtime_domain_revision_player
        FOREIGN KEY (playerId) REFERENCES players (id)
        ON DELETE NO ACTION ON UPDATE NO ACTION
) ENGINE=InnoDB DEFAULT CHARSET=latin1;
##
INSERT INTO runtimeDomainSnapshotRevisions (playerId, revision)
SELECT id, 0 FROM players;
##
DROP PROCEDURE IF EXISTS saveRevisionedRuntimeDomainSnapshot;
##
CREATE PROCEDURE saveRevisionedRuntimeDomainSnapshot(
    p_playerName varchar(40), p_fileName varchar(256), p_data mediumblob,
    p_expectedRevision bigint)
BEGIN
    DECLARE lPlayerId int DEFAULT NULL;
    DECLARE currentRevision bigint DEFAULT NULL;
    DECLARE snapshotExists int DEFAULT 0;
    DECLARE matchingSnapshots int DEFAULT 0;

    SELECT id INTO lPlayerId
    FROM players
    WHERE LOWER(name) = LOWER(p_playerName)
    FOR UPDATE;

    IF lPlayerId IS NULL THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Runtime domain player does not exist';
    END IF;

    INSERT INTO runtimeDomainSnapshotRevisions (playerId, revision)
    VALUES (lPlayerId, 0)
    ON DUPLICATE KEY UPDATE playerId = VALUES(playerId);

    SELECT revision INTO currentRevision
    FROM runtimeDomainSnapshotRevisions
    WHERE playerId = lPlayerId
    FOR UPDATE;

    SELECT COUNT(*) INTO snapshotExists
    FROM npcs
    WHERE npcs.playerid = lPlayerId
        AND npcs.fileName = p_fileName;

    SELECT COUNT(*) INTO matchingSnapshots
    FROM npcs
    WHERE npcs.playerid = lPlayerId
        AND npcs.fileName = p_fileName
        AND npcs.data = p_data;

    IF currentRevision != p_expectedRevision
        AND (snapshotExists = 0 OR matchingSnapshots != snapshotExists) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Stale runtime domain snapshot revision';
    ELSEIF currentRevision = p_expectedRevision
        AND (snapshotExists = 0 OR matchingSnapshots != snapshotExists) THEN
        IF snapshotExists > 0 THEN
            UPDATE npcs
            SET data = p_data
            WHERE npcs.playerid = lPlayerId
                AND npcs.fileName = p_fileName;
        ELSE
            INSERT INTO npcs (playerid, fileName, data)
            VALUES (lPlayerId, p_fileName, p_data);
        END IF;

        UPDATE runtimeDomainSnapshotRevisions
        SET revision = revision + 1
        WHERE playerId = lPlayerId
            AND revision = p_expectedRevision;

        IF ROW_COUNT() != 1 THEN
            SIGNAL SQLSTATE '45000'
                SET MESSAGE_TEXT =
                    'Runtime domain snapshot revision changed';
        END IF;
    END IF;
END;
##
CREATE TABLE runtimeResourceSiteClaims (
    siteIdentity varchar(512) NOT NULL,
    resourceId varchar(128) NOT NULL,
    holding varchar(128) NOT NULL,
    ownerPlayerId int(11) NOT NULL,
    claimedAt timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (siteIdentity),
    CONSTRAINT runtime_resource_site_owner
        FOREIGN KEY (ownerPlayerId) REFERENCES players (id)
        ON DELETE NO ACTION ON UPDATE NO ACTION
) ENGINE=InnoDB DEFAULT CHARSET=latin1;
##
DROP PROCEDURE IF EXISTS claimRuntimeResourceSite;
##
CREATE PROCEDURE claimRuntimeResourceSite(p_playerName varchar(40),
    p_fileName varchar(256), p_data mediumblob, p_expectedRevision bigint,
    p_siteIdentity varchar(512), p_resourceId varchar(128),
    p_holding varchar(128))
BEGIN
    DECLARE lPlayerId int DEFAULT NULL;
    DECLARE currentRevision bigint DEFAULT NULL;
    DECLARE claimOwner int DEFAULT NULL;
    DECLARE claimResource varchar(128) DEFAULT NULL;
    DECLARE claimHolding varchar(128) DEFAULT NULL;
    DECLARE claimExists int DEFAULT 0;
    DECLARE snapshotExists int DEFAULT 0;
    DECLARE didClaim int DEFAULT 0;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    START TRANSACTION;

    SELECT id INTO lPlayerId
    FROM players
    WHERE LOWER(name) = LOWER(p_playerName)
    FOR UPDATE;

    IF lPlayerId IS NOT NULL AND p_expectedRevision >= 0
        AND OCTET_LENGTH(p_data) > 0
        AND OCTET_LENGTH(p_siteIdentity) > 0
        AND OCTET_LENGTH(p_resourceId) > 0
        AND OCTET_LENGTH(p_holding) > 0 THEN
        INSERT INTO runtimeDomainSnapshotRevisions (playerId, revision)
        VALUES (lPlayerId, 0)
        ON DUPLICATE KEY UPDATE playerId = VALUES(playerId);

        SELECT revision INTO currentRevision
        FROM runtimeDomainSnapshotRevisions
        WHERE playerId = lPlayerId
        FOR UPDATE;

        INSERT IGNORE INTO runtimeResourceSiteClaims (siteIdentity,
            resourceId, holding, ownerPlayerId)
        VALUES (p_siteIdentity, p_resourceId, p_holding, lPlayerId);

        SELECT COUNT(*) INTO claimExists
        FROM runtimeResourceSiteClaims
        WHERE siteIdentity = p_siteIdentity;

        IF claimExists = 1 THEN
            SELECT ownerPlayerId, resourceId, holding
            INTO claimOwner, claimResource, claimHolding
            FROM runtimeResourceSiteClaims
            WHERE siteIdentity = p_siteIdentity
            FOR UPDATE;
        END IF;

        IF currentRevision = p_expectedRevision
            AND claimOwner = lPlayerId
            AND claimResource = p_resourceId
            AND claimHolding = p_holding THEN
            SELECT COUNT(*) INTO snapshotExists
            FROM npcs
            WHERE playerid = lPlayerId AND fileName = p_fileName;

            IF snapshotExists > 0 THEN
                UPDATE npcs
                SET data = p_data
                WHERE playerid = lPlayerId AND fileName = p_fileName;
            ELSE
                INSERT INTO npcs (playerid, fileName, data)
                VALUES (lPlayerId, p_fileName, p_data);
            END IF;

            UPDATE runtimeDomainSnapshotRevisions
            SET revision = revision + 1
            WHERE playerId = lPlayerId
                AND revision = p_expectedRevision;

            IF ROW_COUNT() = 1 THEN
                SET didClaim = 1;
                COMMIT;
            ELSE
                ROLLBACK;
            END IF;
        ELSE
            ROLLBACK;
        END IF;
    ELSE
        ROLLBACK;
    END IF;

    SELECT didClaim AS claimed, currentRevision + didClaim AS revision;
END;
