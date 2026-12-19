//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/doors/baseDoor.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("private domain door");

    addDescriptionTemplate("a locked door");
}

/////////////////////////////////////////////////////////////////////////////
public int isLockedFor(object actor)
{
    int ret = 1;
    if (objectp(actor) &&
        function_exists("canUseDomainEntryKey", actor))
    {
        ret = !actor->canUseDomainEntryKey("argalen keep");
    }
    return ret;
}
