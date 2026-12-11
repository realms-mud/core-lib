-- Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
-- See the accompanying LICENSE file for details.
ALTER TABLE quests
    MODIFY COLUMN statesCompleted mediumtext DEFAULT NULL;
##
DROP PROCEDURE IF EXISTS saveQuest;
##
CREATE PROCEDURE saveQuest (p_playerid int, p_quest varchar(200),
    p_name varchar(45), p_state varchar(45), p_statesCompleted mediumtext,
    p_active int, p_completed int)
BEGIN
    DECLARE questId int;

    SELECT id INTO questId
    FROM quests WHERE playerid = p_playerid AND path = p_quest;

    IF questId IS NOT NULL THEN
        UPDATE quests SET name = p_name,
                          state = p_state,
                          statesCompleted = p_statesCompleted,
                          isActive = p_active,
                          isCompleted = p_completed
        WHERE id = questId;
    ELSE
        INSERT INTO quests (playerid, path, name, state, statesCompleted,
            isActive, isCompleted)
        VALUES (p_playerid, p_quest, p_name, p_state, p_statesCompleted,
            p_active, p_completed);
    END IF;
END;
