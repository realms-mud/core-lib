-- Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
-- See the accompanying LICENSE file for details.
DELETE older
FROM temporaryTraits AS older
JOIN temporaryTraits AS newer
    ON older.playerid = newer.playerid
    AND older.id < newer.id;
##
ALTER TABLE temporaryTraits
    ADD UNIQUE KEY temporary_traits_playerid_unique (playerid);
