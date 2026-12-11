-- Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
-- See the accompanying LICENSE file for details.
CREATE TABLE IF NOT EXISTS `sharedCampaigns` (
  `campaignId` varchar(160) NOT NULL,
  `participantIdentity` varchar(256) NOT NULL,
  `holdingIdentity` varchar(256) NOT NULL,
  `status` varchar(32) NOT NULL,
  `revision` bigint(20) NOT NULL DEFAULT 0,
  `payload` mediumblob NOT NULL,
  `createdAt` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `updatedAt` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP
    ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`campaignId`)
) ENGINE=InnoDB DEFAULT CHARSET=latin1;
##
DROP PROCEDURE IF EXISTS createSharedCampaign;
##
CREATE PROCEDURE createSharedCampaign(p_campaignId varchar(160),
    p_participantIdentity varchar(256), p_holdingIdentity varchar(256),
    p_payload mediumblob)
BEGIN
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    IF p_campaignId IS NULL OR p_campaignId = ''
        OR p_participantIdentity IS NULL OR p_participantIdentity = ''
        OR p_holdingIdentity IS NULL OR p_holdingIdentity = ''
        OR p_payload IS NULL OR OCTET_LENGTH(p_payload) = 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Invalid shared campaign create request';
    END IF;

    START TRANSACTION;

    INSERT INTO sharedCampaigns (campaignId, participantIdentity,
        holdingIdentity, status, revision, payload)
    VALUES (p_campaignId, p_participantIdentity, p_holdingIdentity,
        'active', 0, p_payload);

    COMMIT;

    SELECT campaignId, participantIdentity, holdingIdentity, status,
        revision, payload, createdAt, updatedAt
    FROM sharedCampaigns
    WHERE campaignId = p_campaignId;
END;
##
DROP PROCEDURE IF EXISTS loadSharedCampaign;
##
CREATE PROCEDURE loadSharedCampaign(p_campaignId varchar(160))
BEGIN
    SELECT campaignId, participantIdentity, holdingIdentity, status,
        revision, payload, createdAt, updatedAt
    FROM sharedCampaigns
    WHERE campaignId = p_campaignId;
END;
##
DROP PROCEDURE IF EXISTS compareAndSwapSharedCampaign;
##
CREATE PROCEDURE compareAndSwapSharedCampaign(p_campaignId varchar(160),
    p_expectedRevision bigint, p_status varchar(32), p_payload mediumblob)
BEGIN
    DECLARE currentStatus varchar(32) DEFAULT NULL;
    DECLARE currentRevision bigint DEFAULT NULL;
    DECLARE campaignExists int DEFAULT 1;
    DECLARE CONTINUE HANDLER FOR NOT FOUND SET campaignExists = 0;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    IF p_campaignId IS NULL OR p_campaignId = ''
        OR p_expectedRevision < 0
        OR p_payload IS NULL OR OCTET_LENGTH(p_payload) = 0
        OR p_status NOT IN ('active', 'completed', 'failed', 'cancelled') THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Invalid shared campaign update request';
    END IF;

    START TRANSACTION;

    SELECT status, revision INTO currentStatus, currentRevision
    FROM sharedCampaigns
    WHERE campaignId = p_campaignId
    FOR UPDATE;

    IF campaignExists = 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Shared campaign does not exist';
    END IF;

    IF currentRevision <> p_expectedRevision THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Stale shared campaign revision';
    END IF;

    IF currentStatus <> 'active'
        OR p_status NOT IN ('active', 'completed', 'failed', 'cancelled') THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Invalid shared campaign status transition';
    END IF;

    UPDATE sharedCampaigns
    SET status = p_status, payload = p_payload, revision = revision + 1
    WHERE campaignId = p_campaignId AND revision = p_expectedRevision;

    IF ROW_COUNT() <> 1 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Stale shared campaign revision';
    END IF;

    COMMIT;

    SELECT campaignId, participantIdentity, holdingIdentity, status,
        revision, payload, createdAt, updatedAt
    FROM sharedCampaigns
    WHERE campaignId = p_campaignId;
END;
##
DROP PROCEDURE IF EXISTS completeSharedCampaignWithRuntimeDomainSnapshot;
##
CREATE PROCEDURE completeSharedCampaignWithRuntimeDomainSnapshot(
    p_campaignId varchar(160), p_expectedCampaignRevision bigint,
    p_playerName varchar(40), p_fileName varchar(256),
    p_snapshot mediumblob, p_expectedDomainRevision bigint,
    p_payload mediumblob)
BEGIN
    DECLARE lPlayerId int DEFAULT NULL;
    DECLARE currentDomainRevision bigint DEFAULT NULL;
    DECLARE currentCampaignStatus varchar(32) DEFAULT NULL;
    DECLARE currentCampaignRevision bigint DEFAULT NULL;
    DECLARE currentParticipant varchar(256) DEFAULT NULL;
    DECLARE campaignExists int DEFAULT 0;
    DECLARE snapshotExists int DEFAULT 0;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    IF p_campaignId IS NULL OR p_campaignId = ''
        OR p_expectedCampaignRevision < 0
        OR p_playerName IS NULL OR p_playerName = ''
        OR p_fileName IS NULL OR p_fileName = ''
        OR p_snapshot IS NULL OR OCTET_LENGTH(p_snapshot) = 0
        OR p_expectedDomainRevision < 0
        OR p_payload IS NULL OR OCTET_LENGTH(p_payload) = 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Invalid atomic campaign completion request';
    END IF;

    START TRANSACTION;

    SELECT id INTO lPlayerId
    FROM players
    WHERE LOWER(name) = LOWER(p_playerName)
    FOR UPDATE;

    IF lPlayerId IS NULL THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Campaign participant does not exist';
    END IF;

    INSERT INTO runtimeDomainSnapshotRevisions (playerId, revision)
    VALUES (lPlayerId, 0)
    ON DUPLICATE KEY UPDATE playerId = VALUES(playerId);

    SELECT revision INTO currentDomainRevision
    FROM runtimeDomainSnapshotRevisions
    WHERE playerId = lPlayerId
    FOR UPDATE;

    SELECT COUNT(*) INTO campaignExists
    FROM sharedCampaigns
    WHERE campaignId = p_campaignId;

    IF campaignExists = 1 THEN
        SELECT status, revision, participantIdentity
        INTO currentCampaignStatus, currentCampaignRevision,
            currentParticipant
        FROM sharedCampaigns
        WHERE campaignId = p_campaignId
        FOR UPDATE;
    END IF;

    IF campaignExists <> 1
        OR currentCampaignStatus <> 'active'
        OR currentCampaignRevision <> p_expectedCampaignRevision
        OR LOWER(currentParticipant) <>
            CONCAT('player:', LOWER(p_playerName))
        OR currentDomainRevision <> p_expectedDomainRevision THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT =
                'Stale or unauthorized campaign completion request';
    END IF;

    UPDATE sharedCampaigns
    SET status = 'completed', payload = p_payload,
        revision = revision + 1
    WHERE campaignId = p_campaignId
        AND revision = p_expectedCampaignRevision
        AND status = 'active';

    IF ROW_COUNT() <> 1 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Stale shared campaign revision';
    END IF;

    SELECT COUNT(*) INTO snapshotExists
    FROM npcs
    WHERE playerid = lPlayerId AND fileName = p_fileName;

    IF snapshotExists > 0 THEN
        UPDATE npcs
        SET data = p_snapshot
        WHERE playerid = lPlayerId AND fileName = p_fileName;
    ELSE
        INSERT INTO npcs (playerid, fileName, data)
        VALUES (lPlayerId, p_fileName, p_snapshot);
    END IF;

    UPDATE runtimeDomainSnapshotRevisions
    SET revision = revision + 1
    WHERE playerId = lPlayerId
        AND revision = p_expectedDomainRevision;

    IF ROW_COUNT() <> 1 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Stale runtime domain snapshot revision';
    END IF;

    COMMIT;

    SELECT campaignId, participantIdentity, holdingIdentity, status,
        revision, payload, createdAt, updatedAt
    FROM sharedCampaigns
    WHERE campaignId = p_campaignId;
END;
