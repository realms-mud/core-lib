-- Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
-- See the accompanying LICENSE file for details.
CREATE TABLE IF NOT EXISTS localMarketStock (
  `portName` varchar(128) NOT NULL,
  `commodity` varchar(256) NOT NULL,
  `stock` int(11) NOT NULL,
  `target` int(11) NOT NULL,
  `revision` bigint(20) NOT NULL DEFAULT 0,
  `merchantBudget` bigint(20) NOT NULL DEFAULT 0,
  PRIMARY KEY (`portName`, `commodity`)
) ENGINE=InnoDB DEFAULT CHARSET=latin1;
##
CREATE TABLE IF NOT EXISTS localMarketSettlements (
  `quoteId` varchar(512) NOT NULL,
  `portName` varchar(128) NOT NULL,
  `commodity` varchar(256) NOT NULL,
  `marketRevision` bigint(20) NOT NULL,
  `oldStock` int(11) NOT NULL,
  `newStock` int(11) NOT NULL,
  `createdAt` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `playerName` varchar(40) DEFAULT NULL,
  `action` varchar(8) DEFAULT NULL,
  `quantity` int(11) DEFAULT NULL,
  `total` int(11) DEFAULT NULL,
  `target` int(11) DEFAULT NULL,
  `resultingRevision` bigint(20) DEFAULT NULL,
  `oldBudget` bigint(20) DEFAULT NULL,
  `newBudget` bigint(20) DEFAULT NULL,
  `domainRevision` bigint(20) DEFAULT NULL,
  PRIMARY KEY (`quoteId`),
  INDEX `local_market_settlement_key_idx`
    (`portName`, `commodity`, `marketRevision`)
) ENGINE=InnoDB DEFAULT CHARSET=latin1;
##
DROP PROCEDURE IF EXISTS initializeLocalMarketStock;
##
CREATE PROCEDURE initializeLocalMarketStock(p_portName varchar(128),
    p_commodity varchar(256), p_stock int, p_target int,
    p_merchantBudget bigint)
BEGIN
    INSERT INTO localMarketStock (portName, commodity, stock, target,
        merchantBudget, revision)
    VALUES (LOWER(p_portName), LOWER(p_commodity), p_stock, p_target,
        p_merchantBudget, 0)
    ON DUPLICATE KEY UPDATE portName = VALUES(portName);

    SELECT stock, target, merchantBudget, revision
    FROM localMarketStock
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity);
END;
##
DROP PROCEDURE IF EXISTS settleLocalMarketStock;
##
CREATE PROCEDURE settleLocalMarketStock(p_portName varchar(128),
    p_commodity varchar(256), p_quoteId varchar(512), p_action varchar(8),
    p_quantity int, p_total int, p_expectedRevision bigint,
    p_expectedStock int, p_expectedBudget bigint, p_target int,
    p_newStock int, p_newBudget bigint)
BEGIN
    DECLARE currentStock int DEFAULT NULL;
    DECLARE currentTarget int DEFAULT NULL;
    DECLARE currentBudget bigint DEFAULT NULL;
    DECLARE currentRevision bigint DEFAULT NULL;
    DECLARE marketExists int DEFAULT 0;
    DECLARE quoteExists int DEFAULT 0;
    DECLARE didSettle int DEFAULT 0;
    DECLARE CONTINUE HANDLER FOR NOT FOUND SET marketExists = 0;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    START TRANSACTION;
    SELECT stock, target, merchantBudget, revision
    INTO currentStock, currentTarget, currentBudget, currentRevision
    FROM localMarketStock
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity)
    FOR UPDATE;

    IF currentStock IS NOT NULL THEN
        SET marketExists = 1;
    END IF;

    SELECT COUNT(*) INTO quoteExists
    FROM localMarketSettlements
    WHERE quoteId = LOWER(p_quoteId);

    IF marketExists = 1 AND quoteExists = 0 AND p_quantity > 0
        AND p_total > 0 AND LOWER(p_action) IN ('buy', 'sell')
        AND currentRevision = p_expectedRevision
        AND currentStock = p_expectedStock
        AND currentBudget = p_expectedBudget
        AND p_expectedBudget >= 0
        AND currentTarget = p_target
        AND p_newStock = IF(LOWER(p_action) = 'buy',
            p_expectedStock - p_quantity,
            p_expectedStock + p_quantity)
        AND p_newBudget = IF(LOWER(p_action) = 'buy',
            p_expectedBudget + p_total,
            p_expectedBudget - p_total)
        AND p_newStock >= 0 AND p_newStock <= currentTarget
        AND p_newBudget >= 0 THEN
        INSERT INTO localMarketSettlements (quoteId, portName, commodity,
            marketRevision, oldStock, newStock, `action`, quantity, total,
            target, resultingRevision, oldBudget, newBudget)
        VALUES (LOWER(p_quoteId), LOWER(p_portName), LOWER(p_commodity),
            currentRevision, currentStock, p_newStock, LOWER(p_action),
            p_quantity, p_total, currentTarget, currentRevision + 1,
            currentBudget, p_newBudget);

        UPDATE localMarketStock
        SET stock = p_newStock, merchantBudget = p_newBudget,
            revision = revision + 1
        WHERE portName = LOWER(p_portName)
            AND commodity = LOWER(p_commodity)
            AND revision = p_expectedRevision
            AND stock = p_expectedStock
            AND merchantBudget = p_expectedBudget;

        IF ROW_COUNT() = 1 THEN
            SET didSettle = 1;
        END IF;
    END IF;

    IF didSettle = 1 THEN
        COMMIT;
    ELSE
        ROLLBACK;
    END IF;

    SELECT didSettle AS settled, stock, target, merchantBudget, revision
    FROM localMarketStock
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity);
END;
##
DROP PROCEDURE IF EXISTS settleLocalMarketOrder;
##
CREATE PROCEDURE settleLocalMarketOrder(p_playerName varchar(40),
    p_portName varchar(128), p_commodity varchar(256),
    p_quoteId varchar(512), p_action varchar(8), p_quantity int,
    p_total int, p_expectedRevision bigint, p_expectedStock int,
    p_expectedBudget bigint, p_target int, p_newStock int,
    p_newBudget bigint, p_expectedDomainRevision bigint,
    p_snapshot mediumblob)
BEGIN
    DECLARE currentStock int DEFAULT NULL;
    DECLARE currentTarget int DEFAULT NULL;
    DECLARE currentBudget bigint DEFAULT NULL;
    DECLARE currentRevision bigint DEFAULT NULL;
    DECLARE currentDomainRevision bigint DEFAULT NULL;
    DECLARE newDomainRevision bigint DEFAULT NULL;
    DECLARE lPlayerId int DEFAULT NULL;
    DECLARE playerExists int DEFAULT 0;
    DECLARE marketExists int DEFAULT 0;
    DECLARE quoteExists int DEFAULT 0;
    DECLARE snapshotExists int DEFAULT 0;
    DECLARE didSettle int DEFAULT 0;
    DECLARE receiptPlayer varchar(40) DEFAULT NULL;
    DECLARE receiptPort varchar(128) DEFAULT NULL;
    DECLARE receiptCommodity varchar(256) DEFAULT NULL;
    DECLARE receiptAction varchar(8) DEFAULT NULL;
    DECLARE receiptQuantity int DEFAULT NULL;
    DECLARE receiptTotal int DEFAULT NULL;
    DECLARE receiptStock int DEFAULT NULL;
    DECLARE receiptTarget int DEFAULT NULL;
    DECLARE receiptRevision bigint DEFAULT NULL;
    DECLARE receiptDomainRevision bigint DEFAULT NULL;
    DECLARE receiptMarketRevision bigint DEFAULT NULL;
    DECLARE receiptOldStock int DEFAULT NULL;
    DECLARE receiptOldBudget bigint DEFAULT NULL;
    DECLARE receiptBudget bigint DEFAULT NULL;
    DECLARE CONTINUE HANDLER FOR NOT FOUND SET marketExists = 0;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    START TRANSACTION;

    SELECT COUNT(*) INTO playerExists
    FROM players
    WHERE LOWER(name) = LOWER(p_playerName);

    IF playerExists = 1 THEN
        SELECT id INTO lPlayerId
        FROM players
        WHERE LOWER(name) = LOWER(p_playerName)
        FOR UPDATE;
    END IF;

    SELECT COUNT(*) INTO quoteExists
    FROM localMarketSettlements
    WHERE quoteId = LOWER(p_quoteId);

    IF quoteExists = 1 THEN
        SELECT playerName, portName, commodity, `action`, quantity, total,
            marketRevision, oldStock, newStock, target, resultingRevision,
            oldBudget, newBudget, domainRevision
        INTO receiptPlayer, receiptPort, receiptCommodity, receiptAction,
            receiptQuantity, receiptTotal, receiptMarketRevision,
            receiptOldStock, receiptStock, receiptTarget, receiptRevision,
            receiptOldBudget, receiptBudget, receiptDomainRevision
        FROM localMarketSettlements
        WHERE quoteId = LOWER(p_quoteId);

        IF receiptPlayer = LOWER(p_playerName)
            AND receiptPort = LOWER(p_portName)
            AND receiptCommodity = LOWER(p_commodity)
            AND receiptAction = LOWER(p_action)
            AND receiptQuantity = p_quantity
            AND receiptTotal = p_total
            AND receiptMarketRevision = p_expectedRevision
            AND receiptOldStock = p_expectedStock
            AND receiptTarget = p_target
            AND receiptStock = p_newStock
            AND receiptOldBudget = p_expectedBudget
            AND receiptBudget = p_newBudget THEN
            SET didSettle = 1;
        END IF;
    ELSEIF playerExists = 1 AND p_quantity > 0 AND p_total > 0
        AND LOWER(p_action) IN ('buy', 'sell')
        AND p_expectedBudget >= 0 AND p_newBudget >= 0
        AND p_newBudget = IF(LOWER(p_action) = 'buy',
            p_expectedBudget + p_total,
            p_expectedBudget - p_total)
        AND p_expectedDomainRevision >= 0
        AND OCTET_LENGTH(p_snapshot) > 0 THEN
        SELECT stock, target, merchantBudget, revision
        INTO currentStock, currentTarget, currentBudget, currentRevision
        FROM localMarketStock
        WHERE portName = LOWER(p_portName)
            AND commodity = LOWER(p_commodity)
        FOR UPDATE;

        IF currentStock IS NOT NULL THEN
            SET marketExists = 1;
        END IF;

        INSERT INTO runtimeDomainSnapshotRevisions (playerId, revision)
        VALUES (lPlayerId, 0)
        ON DUPLICATE KEY UPDATE playerId = VALUES(playerId);

        SELECT revision INTO currentDomainRevision
        FROM runtimeDomainSnapshotRevisions
        WHERE playerId = lPlayerId
        FOR UPDATE;

        IF marketExists = 1
            AND currentDomainRevision = p_expectedDomainRevision
            AND currentRevision = p_expectedRevision
            AND currentStock = p_expectedStock
            AND currentBudget = p_expectedBudget
            AND currentTarget = p_target
            AND p_newStock = IF(LOWER(p_action) = 'buy',
                p_expectedStock - p_quantity,
                p_expectedStock + p_quantity)
            AND p_newStock >= 0 AND p_newStock <= currentTarget
            AND p_newBudget >= 0 THEN
            SELECT COUNT(*) INTO snapshotExists
            FROM npcs
            WHERE playerid = lPlayerId
                AND fileName = '@runtime-domain-state@';

            IF snapshotExists > 0 THEN
                UPDATE npcs
                SET data = p_snapshot
                WHERE playerid = lPlayerId
                    AND fileName = '@runtime-domain-state@';
            ELSE
                INSERT INTO npcs (playerid, fileName, data)
                VALUES (lPlayerId, '@runtime-domain-state@', p_snapshot);
            END IF;

            UPDATE runtimeDomainSnapshotRevisions
            SET revision = revision + 1
            WHERE playerId = lPlayerId
                AND revision = p_expectedDomainRevision;

            IF ROW_COUNT() = 1 THEN
                SET newDomainRevision = p_expectedDomainRevision + 1;

                INSERT INTO localMarketSettlements (quoteId, portName,
                    commodity, marketRevision, oldStock, newStock,
                    playerName, `action`, quantity, total, target,
                    resultingRevision, oldBudget, newBudget, domainRevision)
                VALUES (LOWER(p_quoteId), LOWER(p_portName),
                    LOWER(p_commodity), currentRevision, currentStock,
                    p_newStock, LOWER(p_playerName), LOWER(p_action),
                    p_quantity, p_total, currentTarget, currentRevision + 1,
                    currentBudget, p_newBudget, newDomainRevision);

                UPDATE localMarketStock
                SET stock = p_newStock, merchantBudget = p_newBudget,
                    revision = revision + 1
                WHERE portName = LOWER(p_portName)
                    AND commodity = LOWER(p_commodity)
                    AND revision = p_expectedRevision
                    AND stock = p_expectedStock
                    AND merchantBudget = p_expectedBudget;

                IF ROW_COUNT() = 1 THEN
                    SET didSettle = 1;
                ELSE
                    ROLLBACK;
                END IF;
            ELSE
                ROLLBACK;
            END IF;
        END IF;
    END IF;

    IF didSettle = 1 THEN
        COMMIT;
        IF quoteExists = 0 THEN
            SET receiptPlayer = LOWER(p_playerName);
            SET receiptPort = LOWER(p_portName);
            SET receiptCommodity = LOWER(p_commodity);
            SET receiptAction = LOWER(p_action);
            SET receiptQuantity = p_quantity;
            SET receiptTotal = p_total;
            SET receiptStock = p_newStock;
            SET receiptTarget = p_target;
            SET receiptRevision = p_expectedRevision + 1;
            SET receiptOldBudget = p_expectedBudget;
            SET receiptBudget = p_newBudget;
            SET receiptDomainRevision = newDomainRevision;
        END IF;
    ELSE
        ROLLBACK;
    END IF;

    SELECT didSettle AS settled, receiptPlayer AS playerName,
        receiptPort AS portName, receiptCommodity AS commodity,
        receiptAction AS action, receiptQuantity AS quantity,
        receiptTotal AS total, receiptStock AS stock,
        receiptTarget AS target, receiptRevision AS revision,
        receiptOldBudget AS oldBudget, receiptBudget AS budget,
        receiptDomainRevision AS domainRevision;
END;
##
CREATE TABLE IF NOT EXISTS contractDeliverySettlements (
    operationId varchar(512) NOT NULL,
    playerName varchar(40) NOT NULL,
    contractId varchar(512) NOT NULL,
    previousDelivered int NOT NULL,
    deliveredQuantity int NOT NULL,
    resultingDelivered int NOT NULL,
    reward int NOT NULL,
    closed tinyint NOT NULL,
    domainRevision bigint NOT NULL,
    PRIMARY KEY (operationId),
    KEY contract_delivery_player (playerName)
) ENGINE=InnoDB DEFAULT CHARSET=latin1;
##
DROP PROCEDURE IF EXISTS settleContractDelivery;
##
CREATE PROCEDURE settleContractDelivery(p_playerName varchar(40),
    p_operationId varchar(512), p_contractId varchar(512),
    p_previousDelivered int, p_deliveredQuantity int,
    p_resultingDelivered int, p_reward int, p_closed tinyint,
    p_expectedDomainRevision bigint, p_snapshot mediumblob)
BEGIN
    DECLARE lPlayerId int DEFAULT NULL;
    DECLARE playerExists int DEFAULT 0;
    DECLARE receiptExists int DEFAULT 0;
    DECLARE snapshotExists int DEFAULT 0;
    DECLARE currentDomainRevision bigint DEFAULT NULL;
    DECLARE resultingDomainRevision bigint DEFAULT NULL;
    DECLARE didSettle int DEFAULT 0;
    DECLARE receiptPlayer varchar(40) DEFAULT NULL;
    DECLARE receiptContract varchar(512) DEFAULT NULL;
    DECLARE receiptPrevious int DEFAULT NULL;
    DECLARE receiptQuantity int DEFAULT NULL;
    DECLARE receiptDelivered int DEFAULT NULL;
    DECLARE receiptReward int DEFAULT NULL;
    DECLARE receiptClosed tinyint DEFAULT NULL;
    DECLARE receiptRevision bigint DEFAULT NULL;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    START TRANSACTION;

    SELECT COUNT(*) INTO playerExists
    FROM players
    WHERE LOWER(name) = LOWER(p_playerName);

    IF playerExists = 1 THEN
        SELECT id INTO lPlayerId
        FROM players
        WHERE LOWER(name) = LOWER(p_playerName)
        FOR UPDATE;
    END IF;

    SELECT COUNT(*) INTO receiptExists
    FROM contractDeliverySettlements
    WHERE operationId = LOWER(p_operationId);

    IF receiptExists = 1 THEN
        SELECT playerName, contractId, previousDelivered,
            deliveredQuantity, resultingDelivered, reward, closed,
            domainRevision
        INTO receiptPlayer, receiptContract, receiptPrevious,
            receiptQuantity, receiptDelivered, receiptReward,
            receiptClosed, receiptRevision
        FROM contractDeliverySettlements
        WHERE operationId = LOWER(p_operationId)
        FOR UPDATE;

        IF receiptPlayer = LOWER(p_playerName)
            AND receiptContract = LOWER(p_contractId)
            AND receiptPrevious = p_previousDelivered
            AND receiptQuantity = p_deliveredQuantity
            AND receiptDelivered = p_resultingDelivered
            AND receiptReward = p_reward
            AND receiptClosed = p_closed THEN
            SET didSettle = 1;
        END IF;
    ELSEIF playerExists = 1
        AND p_previousDelivered >= 0
        AND p_deliveredQuantity > 0
        AND p_resultingDelivered =
            p_previousDelivered + p_deliveredQuantity
        AND p_reward >= 0
        AND p_closed IN (0, 1)
        AND p_expectedDomainRevision >= 0
        AND OCTET_LENGTH(p_snapshot) > 0 THEN
        INSERT INTO runtimeDomainSnapshotRevisions (playerId, revision)
        VALUES (lPlayerId, 0)
        ON DUPLICATE KEY UPDATE playerId = VALUES(playerId);

        SELECT revision INTO currentDomainRevision
        FROM runtimeDomainSnapshotRevisions
        WHERE playerId = lPlayerId
        FOR UPDATE;

        IF currentDomainRevision = p_expectedDomainRevision THEN
            SELECT COUNT(*) INTO snapshotExists
            FROM npcs
            WHERE playerid = lPlayerId
                AND fileName = '@runtime-domain-state@';

            IF snapshotExists > 0 THEN
                UPDATE npcs
                SET data = p_snapshot
                WHERE playerid = lPlayerId
                    AND fileName = '@runtime-domain-state@';
            ELSE
                INSERT INTO npcs (playerid, fileName, data)
                VALUES (lPlayerId, '@runtime-domain-state@', p_snapshot);
            END IF;

            UPDATE runtimeDomainSnapshotRevisions
            SET revision = revision + 1
            WHERE playerId = lPlayerId
                AND revision = p_expectedDomainRevision;

            IF ROW_COUNT() = 1 THEN
                SET resultingDomainRevision =
                    p_expectedDomainRevision + 1;

                INSERT INTO contractDeliverySettlements (operationId,
                    playerName, contractId, previousDelivered,
                    deliveredQuantity, resultingDelivered, reward, closed,
                    domainRevision)
                VALUES (LOWER(p_operationId), LOWER(p_playerName),
                    LOWER(p_contractId), p_previousDelivered,
                    p_deliveredQuantity, p_resultingDelivered, p_reward,
                    p_closed, resultingDomainRevision);

                SET didSettle = 1;
            END IF;
        END IF;
    END IF;

    IF didSettle = 1 THEN
        COMMIT;
        IF receiptExists = 0 THEN
            SET receiptPlayer = LOWER(p_playerName);
            SET receiptContract = LOWER(p_contractId);
            SET receiptPrevious = p_previousDelivered;
            SET receiptQuantity = p_deliveredQuantity;
            SET receiptDelivered = p_resultingDelivered;
            SET receiptReward = p_reward;
            SET receiptClosed = p_closed;
            SET receiptRevision = resultingDomainRevision;
        END IF;
    ELSE
        ROLLBACK;
    END IF;

    SELECT didSettle AS settled, receiptPlayer AS playerName,
        receiptContract AS contractId, receiptPrevious AS previousDelivered,
        receiptQuantity AS deliveredQuantity,
        receiptDelivered AS resultingDelivered,
        receiptReward AS reward, receiptClosed AS closed,
        receiptRevision AS domainRevision;
END;
