//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/items/key.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    set("name", "domain entry key");
    set("short", "a domain entry key");
    set("long", "A key bound to its owner's private domain entrance.");
    set("value", 1);
    set("no sell", 1);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void configureDomainEntryKey(string owner, string holding)
{
    if (stringp(owner) && sizeof(owner) && stringp(holding) &&
        sizeof(holding))
    {
        set("domain key owner", owner);
        set("domain key holding", holding);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask string domainEntryKeyOwner()
{
    return query("domain key owner");
}

/////////////////////////////////////////////////////////////////////////////
public nomask string domainEntryKeyHolding()
{
    return query("domain key holding");
}
