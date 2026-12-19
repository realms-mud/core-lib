//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("pine stand");
    addAdjectives(({ "majestic", "towering", "tall", "massive" }));

    // Time of Day Descriptions
    addTimeOfDayDescription("dawn", ({
        "with branches just catching the faint dawn light",
        "outlined softly as the day begins"
        }));
    addTimeOfDayDescription("morning", ({
        "bathed in gentle morning light",
        "with sunlight filtering through the needles"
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
        "with needles glowing in the golden evening light",
        "as the sun sets behind the dense canopy"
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
    addSeasonDescription("spring", ({ " with brilliant green new growth "
        "sprouting", " sprouting new growth" }));
    addSeasonDescription("summer", ({ " with branches laden with closed "
        "cones", " covered with a thick blanket of needles" }));
    addSeasonDescription("autumn", ({ " with cones fallen to the ground "
        "wide open", " with cones and some needles carpeting the "
        "ground" }));

    addAlias("pine");
    addAlias("pines");
    addAlias("stand of pines");
    addAlias("trees");
    addAlias("tree");
    addAlias("pine tree");
    addAlias("pine trees");

    addDescriptionTemplate("a stand of ##Adjective## pine trees");
    addItemTemplate("The stand of pines is composed of several "
        "thick-trunked, towering evergreen trees. Their bark is "
        "reddish-brown and deeply furrowed, and their branches spread "
        "wide with dense needle foliage. In season, cones hang from "
        "the branches, and the air is filled with the resinous scent "
        "of pine. Moss and lichen cling to the roots, and the filtered "
        "light creates shifting patterns on the forest floor. "
        "Occasionally, you spot a bird or small creature darting among "
        "the branches.");

    harvestableResource("pine", 25, 
        "/lib/instances/items/materials/wood/pine.c",
        "a heavily-forested stand of pine trees. Several trees remain",
        ({ "conifer", "evergreen", "pine tree", "tree" }));
    harvestRequiresTool("pine", "axe");

    harvestableResource("pine cone", 25,
        "/lib/instances/items/food/plants/seeds/pine-cone.c", 0,
        ({ "cone", "pinecone", "conifer cone" }));
    limitHarvestBySeason("pine cone", "summer");

    harvestableResource("pine nut", 25,
        "/lib/instances/items/food/plants/nuts/pine-nut.c", 0,
        ({ "nut" }));
    limitHarvestBySeason("pine nut", "summer");
    enableCrewProductionForResourceWithSchedule(
        "pine", "pine-stand",
        "pine-timber", "forester", ([
            "reserve": 297,
            "output per cycle": 9,
            "capacity": 55,
            "cycle seconds": 43200
        ]));
    enableCrewProductionForResourceWithSchedule(
        "pine cone", "pine-stand",
        "pine-cone-produce", "farmer", ([
            "reserve": 50,
            "output per cycle": 2,
            "capacity": 12,
            "cycle seconds": 86400,
            "seasons": ({ "summer" })
        ]));
    enableCrewProductionForResourceWithSchedule(
        "pine nut", "pine-stand",
        "pine-nut-produce", "farmer", ([
            "reserve": 83,
            "output per cycle": 2,
            "capacity": 14,
            "cycle seconds": 72000,
            "seasons": ({ "summer" })
        ]));
    harvestableResource("pine resin", 15,
        "/lib/instances/items/materials/resin/pine-resin.c", 0,
        ({ "resin", "sap" }));
    enableCrewProductionForResourceWithSchedule(
        "pine resin", "pine-stand",
        "pine-resin-produce", "farmer", ([
            "reserve": 60,
            "output per cycle": 1,
            "capacity": 7,
            "cycle seconds": 190800
        ]));

}
