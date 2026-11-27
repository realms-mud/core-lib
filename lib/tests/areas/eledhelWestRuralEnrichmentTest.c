//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#include <functionlist.h>
inherit "/lib/tests/framework/testFixture.c";

object Region;
object Square;
object *Residents = ({});

protected void selectTestMethods(string *selectedTests)
{
    ignoreList -= selectedTests;
    foreach (string test in functionlist(this_object(),
        RETURN_FUNCTION_NAME | NAME_INHERITED))
    {
        if (member(selectedTests, test) < 0)
        {
            ignoreList += ({ test });
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    selectTestMethods(({
        "MotherTreeEnrichesBoughcrossWithoutChangingItsFootprint"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Region = clone_object("/areas/eledhel/west-rural/region.c");
    Square = clone_object("/areas/eledhel/west-rural/23x2.c");
    Residents = ({});

    foreach (object resident in all_inventory(Square))
    {
        if (function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc())
        {
            Residents += ({ resident });
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    foreach (object resident in Residents)
    {
        if (objectp(resident))
        {
            destruct(resident);
        }
    }
    if (objectp(Square))
    {
        destruct(Square);
    }
    if (objectp(Region))
    {
        destruct(Region);
    }
}

/////////////////////////////////////////////////////////////////////////////
void MotherTreeEnrichesBoughcrossWithoutChangingItsFootprint()
{
    int registeredRooms = 0;
    for (int x = 0; x < Region->xDimension(); x++)
    {
        for (int y = 0; y < Region->yDimension(); y++)
        {
            mapping coordinate = Region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                registeredRooms++;
            }
        }
    }

    ExpectEq(25, Region->xDimension());
    ExpectEq(10, Region->yDimension());
    ExpectEq(124, registeredRooms);
    ExpectEq("/areas/eledhel/west-rural/23x2.c",
        Region->coordinateToMapping(23, 2)["name"]);
    ExpectEq("/areas/eledhel/west-rural/22x2.c",
        Square->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/west-rural/23x1.c",
        Square->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/west-rural/orchard-hamlet/cooperage.c",
        Square->getExitDirections()["default"]["east"]);
    ExpectTrue(Square->isEnvironmentalElement("Mother Tree"));
    ExpectTrue(Square->isEnvironmentalElement("oldest pear"));
    ExpectTrue(Square->isEnvironmentalElement("orchard access board"));
}
