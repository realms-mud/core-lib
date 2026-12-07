//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("ashgate-ford", "temperate", 1475, 245, 80, 0);
    setRegionName("Ashgate Ford");
    setRegionType("rural");
    setRegionLevel(5);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/willowweir/12x0.c");
    setCoordinate(11, 9,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/11x9.c", "road");
    setCoordinate(10, 9,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/10x9.c", "road");
    setCoordinate(9, 9,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/9x9.c", "road");
    setCoordinate(9, 8,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/9x8.c", "road");
    setCoordinate(10, 8,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/10x8.c", "road");
    setCoordinate(11, 8,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/11x8.c", "road");
    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x8.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x7.c", "road");
    setCoordinate(16, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x7.c", "road");
    setCoordinate(16, 6,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x6.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x6.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x6.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x5.c", "road");
    setCoordinate(15, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x5.c", "road");
    setCoordinate(16, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x5.c", "road");
    setCoordinate(17, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/17x5.c", "road");
    setCoordinate(17, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/17x4.c", "road");
    setCoordinate(16, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x4.c", "road");
    setCoordinate(15, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x4.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x4.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x4.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x3.c", "road");
    setCoordinate(13, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x3.c", "road");
    setCoordinate(14, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x3.c", "road");
    setCoordinate(15, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x3.c", "road");
    setCoordinate(16, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x3.c", "road");
    setCoordinate(16, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x2.c", "road");
    setCoordinate(15, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x2.c", "road");
    setCoordinate(14, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x2.c", "road");
    setCoordinate(13, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x2.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x2.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x1.c", "road");
    setCoordinate(13, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x1.c", "road");
    setCoordinate(14, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x1.c", "road");
    setCoordinate(15, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x1.c", "road");
    setCoordinate(16, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x1.c", "road");
    setCoordinate(16, 0,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/16x0.c", "road");
    setCoordinate(15, 0,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/15x0.c", "road");
    setCoordinate(14, 0,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/14x0.c", "road");
    setCoordinate(13, 0,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/13x0.c", "road");
    setExitCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x0.c", "north");

    setCoordinate(8, 9,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/south-track.c",
        "path");
    setCoordinate(7, 9,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/ash-gate.c",
        "path");
    setCoordinate(6, 9,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/common-yard.c",
        "room");
    setCoordinate(6, 8,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/lamb-fold.c",
        "room");
    setCoordinate(6, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/spring-house.c",
        "room");
    setCoordinate(7, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/oat-close.c",
        "room");
    setCoordinate(8, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/ditch-foot.c",
        "path");
    setCoordinate(9, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/stone-footbridge.c",
        "path");
    setCoordinate(10, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/north-plot.c",
        "path");
    setCoordinate(11, 7,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/road-return.c",
        "path");

    setCoordinate(18, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/east-bank.c",
        "path");
    setCoordinate(19, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/mill-race.c",
        "path");
    setCoordinate(20, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/ford-stones.c",
        "room");
    setCoordinate(20, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/sluice-wall.c",
        "room");
    setCoordinate(20, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/reed-bend.c",
        "room");
    setCoordinate(19, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/willow-bank.c",
        "room");
    setCoordinate(18, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/stone-weir.c",
        "room");
    setCoordinate(18, 4,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/west-bank.c",
        "path");
    setCoordinate(21, 5,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x0.c",
        "room");
    setCoordinate(21, 6,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x1.c",
        "room");
    setCoordinate(22, 6,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/13x1.c",
        "room");

    setCoordinate(11, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/field-lane.c",
        "path");
    setCoordinate(10, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/old-oak.c",
        "room");
    setCoordinate(9, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/first-marker.c",
        "room");
    setCoordinate(8, 3,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/wall-glimpse.c",
        "room");
    setCoordinate(8, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/bench-stone.c",
        "room");
    setCoordinate(9, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/survey-pole.c",
        "path");
    setCoordinate(10, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/hedge-gap.c",
        "path");
    setCoordinate(11, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/roadward-turn.c",
        "path");

    setCoordinate(17, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/queue-lane.c",
        "path");
    setCoordinate(18, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/outer-rail.c",
        "path");
    setCoordinate(19, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/covered-table.c",
        "room");
    setCoordinate(20, 2,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/records-shed.c",
        "room");
    setCoordinate(20, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/east-lane.c",
        "path");
    setCoordinate(19, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/return-rail.c",
        "path");
    setCoordinate(18, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/holding-bay.c",
        "room");
    setCoordinate(17, 1,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/shelter.c",
        "room");
    setCoordinate(17, 0,
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/clear-lane.c",
        "path");
}
