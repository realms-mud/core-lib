//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("honeycrisp apple stand");
    addAdjectives(({ "majestic", "towering", "tall", "slender" }));

    // Time of Day Descriptions
    addTimeOfDayDescription("dawn", ({
        "with branches just catching the faint dawn light",
        "outlined softly as the day begins"
        }));
    addTimeOfDayDescription("morning", ({
        "bathed in gentle morning light",
        "with sunlight filtering through the leaves"
        }));
    addTimeOfDayDescription("noon", ({
        "clearly visible in the full light of day",
        "casting dappled shade at midday"
        }));
    addTimeOfDayDescription("afternoon", ({
        "with shadows stretching beneath the branches",
        "standing quietly in the afternoon warmth"
        }));
    addTimeOfDayDescription("evening", ({
        "with leaves glowing in the golden evening light",
        "as the sun sets behind the broad canopy"
        }));
    addTimeOfDayDescription("dusk", ({
        "with details fading in the last light of day",
        "becoming silhouettes as dusk settles"
        }));
    addTimeOfDayDescription("night", ({
        "outlined in the darkness",
        "discernable only as a darker shape against the night"
        }));
    addTimeOfDayDescription("midnight", ({
        "barely visible under the midnight sky",
        "lost in the deep shadows of night"
        }));

    // Season Descriptions
    addSeasonDescription("winter", ({ " covered with a thick layer of snow",
        " layered with a dusting of snow", " encased in a film of ice" }));
    addSeasonDescription("spring", ({ " with leaves just beginning to bud",
        " sprouting new growth", " with branches laden with white "
        "flowers" }));
    addSeasonDescription("summer", ({ " with branches laden with fruit",
        " covered with a thick blanket of leaves" }));
    addSeasonDescription("autumn", ({ " carpeting the ground in fruit and "
        "fallen leaves of red, yellow, and orange", " with leaves in a "
        "vivid array of yellow, red, and orange colors" }));

    addAlias("honeycrisp apple");
    addAlias("honeycrisp apples");
    addAlias("stand of honeycrisp apples");
    addAlias("apple");
    addAlias("apples");
    addAlias("trees");
    addAlias("tree");
    addAlias("honeycrisp apple tree");
    addAlias("honeycrisp apple trees");
    addAlias("apple tree");
    addAlias("apple trees");

    addDescriptionTemplate("a stand of ##Adjective## honeycrisp apple "
        "trees");
    addItemTemplate("The stand of honeycrisp apples is composed of "
        "several sturdy-trunked, productive trees. Their bark is "
        "smooth and grayish-brown, and their branches spread wide, "
        "forming a pleasant canopy overhead. In season, crisp red and "
        "yellow striped apples hang from the branches, and the air is "
        "filled with the sweet scent of ripening fruit. Moss and "
        "lichen cling to the roots, and the filtered light creates "
        "shifting patterns on the orchard floor. Occasionally, you "
        "spot a bird or bee visiting among the branches.");

    harvestableResource("honeycrisp apple tree", 25, 
        "/lib/instances/items/materials/wood/apple.c",
        "a heavily-forested stand of honeycrisp apple trees. Several "
        "trees remain", ({ "apple tree", "tree" }));
    harvestRequiresTool("honeycrisp apple tree", "axe");

    harvestableResource("honeycrisp apple", 10,
        "/lib/instances/items/food/plants/fruit/honeycrisp-apple.c", 0,
        ({ "apple" }));
    limitHarvestBySeason("honeycrisp apple", "summer");
    enableCrewProductionForResourceWithSchedule(
        "honeycrisp apple tree", "honeycrisp-apple-stand",
        "honeycrisp-apple-tree-timber", "forester", ([
            "reserve": 241,
            "output per cycle": 7,
            "capacity": 45,
            "cycle seconds": 72000
        ]));
    enableCrewProductionForResourceWithSchedule(
        "honeycrisp apple", "honeycrisp-apple-stand",
        "honeycrisp-apple-produce", "farmer", ([
            "reserve": 30,
            "output per cycle": 1,
            "capacity": 9,
            "cycle seconds": 90000,
            "seasons": ({ "summer" })
        ]));
}
