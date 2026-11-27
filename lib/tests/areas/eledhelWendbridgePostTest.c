//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Site;
object Overland;
object Road;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Site = clone_object("/areas/eledhel/west-rural/wendbridge/region.c");
    Overland = clone_object("/areas/eledhel/west-rural/region.c");
    Road = clone_object("/areas/eledhel/west-rural/14x5.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Road))
    {
        destruct(Road);
    }
    if (objectp(Overland))
    {
        destruct(Overland);
    }
    if (objectp(Site))
    {
        destruct(Site);
    }
}

/////////////////////////////////////////////////////////////////////////////
private int registeredRoomCount(object region)
{
    int count = 0;
    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping coordinate = region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                count++;
            }
        }
    }

    return count;
}

/////////////////////////////////////////////////////////////////////////////
private int hasResident(object room, string name)
{
    int found = 0;
    if (objectp(room))
    {
        foreach (object resident in all_inventory(room))
        {
            if (function_exists("isRealizationOfNpc", resident) &&
                resident->isRealizationOfNpc() && resident->id(name))
            {
                found = 1;
            }
        }
    }

    return found;
}

/////////////////////////////////////////////////////////////////////////////
private int hasChronicleAtFordsChapter(object room)
{
    int found = 0;
    if (objectp(room))
    {
        foreach (object item in all_inventory(room))
        {
            if (function_exists("readChapter", item) &&
                function_exists("numChapters", item) &&
                item->numChapters() >= 7)
            {
                string chapter = item->readChapter(7);
                if (stringp(chapter) &&
                    strstr(chapter, "On River Fords and Defense") >= 0)
                {
                    found = 1;
                }
            }
        }
    }

    return found;
}

/////////////////////////////////////////////////////////////////////////////
void WendbridgePostHasThreeLinkedRoomsAndPreservesTheOverland()
{
    object entry = Site->getEnvironment("0x0");
    object office = Site->getEnvironment("0x1");
    object tower = Site->getEnvironment("0x2");

    ExpectEq(1, Site->xDimension());
    ExpectEq(3, Site->yDimension());
    ExpectEq(3, registeredRoomCount(Site));
    ExpectEq(124, registeredRoomCount(Overland));
    ExpectEq("/areas/eledhel/west-rural/14x5.c", Site->entryPoint());

    ExpectEq("/areas/eledhel/west-rural/wendbridge/0x0.c",
        Road->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/west-rural/13x5.c",
        Road->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/west-rural/15x5.c",
        Road->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/west-rural/14x5.c",
        entry->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/west-rural/wendbridge/0x1.c",
        entry->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/west-rural/wendbridge/0x0.c",
        office->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/west-rural/wendbridge/0x2.c",
        office->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/west-rural/wendbridge/0x1.c",
        tower->getExitDirections()["default"]["south"]);

    ExpectTrue(Road->isEnvironmentalElement("toll bar"));
    ExpectTrue(hasResident(office, "Ysolde Carrow"));
    ExpectTrue(hasResident(tower, "Haskel"));
    ExpectTrue(office->isEnvironmentalElement("toll book"));
    ExpectTrue(office->isEnvironmentalElement("map of lanes"));
    ExpectTrue(office->isEnvironmentalElement("chapter marker"));
    ExpectTrue(hasChronicleAtFordsChapter(office));
    ExpectTrue(tower->isEnvironmentalElement("lantern"));
    ExpectTrue(tower->isEnvironmentalElement("sleeping cot"));
}
