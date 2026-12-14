-- Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
-- See the accompanying LICENSE file for details.
ALTER TABLE localMarketStock
    ADD COLUMN scheduleConfigured tinyint NOT NULL DEFAULT 0,
    ADD COLUMN restockRate int NOT NULL DEFAULT 0,
    ADD COLUMN consumeRate int NOT NULL DEFAULT 0,
    ADD COLUMN intervalSeconds int NOT NULL DEFAULT 0,
    ADD COLUMN budgetLimit bigint NOT NULL DEFAULT 0,
    ADD COLUMN creditPerConsumedUnit bigint NOT NULL DEFAULT 0,
    ADD COLUMN lastScheduleTime bigint NOT NULL DEFAULT 0,
    ADD COLUMN cumulativeNpcRestocked bigint NOT NULL DEFAULT 0,
    ADD COLUMN cumulativeNpcConsumed bigint NOT NULL DEFAULT 0;
##
CREATE TABLE IF NOT EXISTS localMarketNpcActivity (
    portName varchar(128) NOT NULL,
    commodity varchar(256) NOT NULL,
    scheduleTime bigint NOT NULL,
    activityType varchar(16) NOT NULL,
    quantity int NOT NULL,
    createdAt timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (portName, commodity, scheduleTime, activityType),
    INDEX local_market_npc_activity_period_idx
        (portName, commodity, scheduleTime)
) ENGINE=InnoDB DEFAULT CHARSET=latin1;
##
DROP PROCEDURE IF EXISTS configureLocalMarketSchedule;
##
CREATE PROCEDURE configureLocalMarketSchedule(p_portName varchar(128),
    p_commodity varchar(256), p_restockRate int, p_consumeRate int,
    p_intervalSeconds int, p_budgetLimit bigint,
    p_creditPerConsumedUnit bigint, p_startTime bigint)
BEGIN
    DECLARE currentStock int DEFAULT NULL;
    DECLARE marketExists int DEFAULT 1;
    DECLARE CONTINUE HANDLER FOR NOT FOUND SET marketExists = 0;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    IF p_portName IS NULL OR p_portName = ''
        OR p_commodity IS NULL OR p_commodity = ''
        OR p_restockRate < 0 OR p_consumeRate < 0
        OR p_intervalSeconds <= 0 OR p_budgetLimit < 0
        OR p_creditPerConsumedUnit < 0 OR p_startTime < 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Invalid local market schedule';
    END IF;

    START TRANSACTION;

    SELECT stock INTO currentStock
    FROM localMarketStock
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity)
    FOR UPDATE;

    IF marketExists = 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Local market stock does not exist';
    END IF;

    UPDATE localMarketStock
    SET lastScheduleTime = IF(scheduleConfigured = 0, p_startTime,
            lastScheduleTime),
        scheduleConfigured = 1, restockRate = p_restockRate,
        consumeRate = p_consumeRate, intervalSeconds = p_intervalSeconds,
        budgetLimit = p_budgetLimit,
        creditPerConsumedUnit = p_creditPerConsumedUnit
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity);

    COMMIT;

    SELECT 1 AS configured, restockRate, consumeRate, intervalSeconds,
        budgetLimit, creditPerConsumedUnit, lastScheduleTime
    FROM localMarketStock
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity);
END;
##
DROP PROCEDURE IF EXISTS advanceLocalMarketSchedule;
##
CREATE PROCEDURE advanceLocalMarketSchedule(p_portName varchar(128),
    p_commodity varchar(256), p_now bigint, p_maxPeriods int)
BEGIN
    DECLARE currentStock int DEFAULT NULL;
    DECLARE currentTarget int DEFAULT NULL;
    DECLARE currentBudget bigint DEFAULT NULL;
    DECLARE currentRevision bigint DEFAULT NULL;
    DECLARE configured tinyint DEFAULT 0;
    DECLARE currentRestockRate int DEFAULT 0;
    DECLARE currentConsumeRate int DEFAULT 0;
    DECLARE currentIntervalSeconds int DEFAULT 0;
    DECLARE currentBudgetLimit bigint DEFAULT 0;
    DECLARE currentCreditPerConsumedUnit bigint DEFAULT 0;
    DECLARE currentLastScheduleTime bigint DEFAULT 0;
    DECLARE currentNpcRestocked bigint DEFAULT 0;
    DECLARE currentNpcConsumed bigint DEFAULT 0;
    DECLARE marketExists int DEFAULT 1;
    DECLARE periodsDue bigint DEFAULT 0;
    DECLARE periodsAdvanced int DEFAULT 0;
    DECLARE periodsToProcess int DEFAULT 0;
    DECLARE periodRestocked int DEFAULT 0;
    DECLARE periodConsumed int DEFAULT 0;
    DECLARE periodTime bigint DEFAULT 0;
    DECLARE CONTINUE HANDLER FOR NOT FOUND SET marketExists = 0;
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    IF p_portName IS NULL OR p_portName = ''
        OR p_commodity IS NULL OR p_commodity = ''
        OR p_now < 0 OR p_maxPeriods <= 0 OR p_maxPeriods > 1000 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Invalid local market schedule advance';
    END IF;

    START TRANSACTION;

    SELECT stock, target, merchantBudget, revision, scheduleConfigured,
        restockRate, consumeRate, intervalSeconds, budgetLimit,
        creditPerConsumedUnit, lastScheduleTime, cumulativeNpcRestocked,
        cumulativeNpcConsumed
    INTO currentStock, currentTarget, currentBudget, currentRevision,
        configured, currentRestockRate, currentConsumeRate,
        currentIntervalSeconds, currentBudgetLimit,
        currentCreditPerConsumedUnit, currentLastScheduleTime,
        currentNpcRestocked, currentNpcConsumed
    FROM localMarketStock
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity)
    FOR UPDATE;

    IF marketExists = 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Local market stock does not exist';
    END IF;

    IF configured = 1 AND currentIntervalSeconds > 0
        AND p_now >= currentLastScheduleTime THEN
        SET periodsDue = FLOOR((p_now - currentLastScheduleTime) /
            currentIntervalSeconds);
        SET periodsAdvanced = LEAST(periodsDue, p_maxPeriods);
    END IF;

    SET periodsToProcess = periodsAdvanced;

    WHILE periodsToProcess > 0 DO
        SET periodTime = currentLastScheduleTime + currentIntervalSeconds;
        SET periodRestocked = LEAST(currentRestockRate,
            currentTarget - currentStock);
        SET currentStock = currentStock + periodRestocked;
        SET periodConsumed = LEAST(currentConsumeRate, currentStock);
        SET currentStock = currentStock - periodConsumed;
        SET currentBudget = IF(currentBudget >= currentBudgetLimit,
            currentBudget,
            LEAST(currentBudgetLimit, currentBudget + periodConsumed *
                currentCreditPerConsumedUnit));
        SET currentNpcRestocked = currentNpcRestocked + periodRestocked;
        SET currentNpcConsumed = currentNpcConsumed + periodConsumed;
        SET currentLastScheduleTime = periodTime;

        INSERT INTO localMarketNpcActivity (portName, commodity,
            scheduleTime, activityType, quantity)
        VALUES (LOWER(p_portName), LOWER(p_commodity), periodTime,
            'restock', periodRestocked);

        INSERT INTO localMarketNpcActivity (portName, commodity,
            scheduleTime, activityType, quantity)
        VALUES (LOWER(p_portName), LOWER(p_commodity), periodTime,
            'consume', periodConsumed);

        SET periodsToProcess = periodsToProcess - 1;
    END WHILE;

    IF periodsAdvanced > 0 THEN
        UPDATE localMarketStock
        SET stock = currentStock, merchantBudget = currentBudget,
            revision = revision + periodsAdvanced,
            lastScheduleTime = currentLastScheduleTime,
            cumulativeNpcRestocked = currentNpcRestocked,
            cumulativeNpcConsumed = currentNpcConsumed
        WHERE portName = LOWER(p_portName)
            AND commodity = LOWER(p_commodity);
    END IF;

    COMMIT;

    SELECT periodsAdvanced AS periodsAdvanced, stock, target,
        merchantBudget, revision, lastScheduleTime,
        cumulativeNpcRestocked, cumulativeNpcConsumed
    FROM localMarketStock
    WHERE portName = LOWER(p_portName)
        AND commodity = LOWER(p_commodity);
END;
