//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask void movePlayerToStart(object player)
{
    mapping resolution = player->resolveSavedLocation();
    object startingLocation = resolution["room"];

    if (startingLocation)
    {
        startingLocation->enterEnvironment(player);
    }
    else
    {
        startingLocation = load_object(StartLocation());
        startingLocation->enterEnvironment(player);
    }

    if (resolution["used fallback"])
    {
        tell_object(player, "Doh! The room you were last in during your "
            "previous session is unavailable.\nYou have been moved to a "
            "safe location.\n");
    }

    say(sprintf("%s has arrived.\n", player->Name()));
}

/////////////////////////////////////////////////////////////////////////////
private nomask object checkIfPlayerObjectExists(string name)
{
    object ret = 0;

    object *playersWithName = filter(users(), (: $1->RealName() == $2 :), name);

    if (sizeof(playersWithName))
    {
        ret = playersWithName[0];
        if (member(inherit_list(ret), "/lib/realizations/player.c") < 0)
        {
            ret = 0;
        }
        if (ret)
        {
            movePlayerToStart(ret);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask object loadNewPlayerObject(string name)
{
    object ret = 0;
    object dataAccess = load_object("/lib/modules/secure/dataAccess.c");
    switch (dataAccess->playerType(name))
    {
        case "owner":
        case "god":
        case "demigod":
        case "archwizard":
        case "sage":
        case "elder":
        case "admin":
        case "senior":
        case "highwizard":
        case "emeritus":
        case "creator":
        case "wizard":
        case "apprentice":
        {
            ret = clone_object("/lib/realizations/wizard.c");
            ret->registerEvent(clone_object(
                "/lib/modules/creation/initializePlayer.c"));
            ret->restore(name);
            ret->updateLoginTime();
            break;
        }
        default:
        {
            ret = clone_object("/lib/realizations/player.c");
            ret->registerEvent(clone_object(
                "/lib/modules/creation/initializePlayer.c"));
            ret->restore(name);

            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void reportUserLogin(object user)
{
    object channels = getService("channel");
    if (channels)
    {
        string address = query_ip_number(user) || "???";
        channels->registerUser(user);
        channels->broadcastMessage("status", sprintf("%s (%s) has joined"
            " the game.\n", capitalize(user->RealName()), address), user);
        user->setProperty("IP address", address);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getPlayerObject(string name)
{
    object ret = checkIfPlayerObjectExists(name);
    if (!ret)
    {
        ret = loadNewPlayerObject(name);
    }

    call_out("reportUserLogin", 1, ret);
    return ret;
}
