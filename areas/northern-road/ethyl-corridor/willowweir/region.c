//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("willowweir", "temperate", 1470, 265, 70, 0);
    setRegionName("Willowweir");
    setRegionType("rural");
    setRegionLevel(5);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/willowweir/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/willowweir-south-farms/12x0.c");
    setCoordinate(11, 9,
        "/areas/northern-road/ethyl-corridor/willowweir/11x9.c", "road");
    setCoordinate(10, 9,
        "/areas/northern-road/ethyl-corridor/willowweir/10x9.c", "road");
    setCoordinate(9, 9,
        "/areas/northern-road/ethyl-corridor/willowweir/9x9.c", "road");
    setCoordinate(9, 8,
        "/areas/northern-road/ethyl-corridor/willowweir/9x8.c", "road");
    setCoordinate(10, 8,
        "/areas/northern-road/ethyl-corridor/willowweir/10x8.c", "road");
    setCoordinate(11, 8,
        "/areas/northern-road/ethyl-corridor/willowweir/11x8.c", "road");
    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/willowweir/12x8.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/15x7.c", "road");
    setCoordinate(16, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/16x7.c", "road");
    setCoordinate(16, 6,
        "/areas/northern-road/ethyl-corridor/willowweir/16x6.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/willowweir/15x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/willowweir/14x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/willowweir/13x6.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/willowweir/12x6.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/14x5.c", "road");
    setCoordinate(15, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/15x5.c", "road");
    setCoordinate(16, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/16x5.c", "road");
    setCoordinate(17, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/17x5.c", "road");
    setCoordinate(17, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/17x4.c", "road");
    setCoordinate(16, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/16x4.c", "road");
    setCoordinate(15, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/15x4.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/14x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/13x4.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/12x4.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/12x3.c", "road");
    setCoordinate(13, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/13x3.c", "road");
    setCoordinate(14, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/14x3.c", "road");
    setCoordinate(15, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/15x3.c", "road");
    setCoordinate(16, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/16x3.c", "road");
    setCoordinate(16, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/16x2.c", "road");
    setCoordinate(15, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/15x2.c", "road");
    setCoordinate(14, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/14x2.c", "road");
    setCoordinate(13, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/13x2.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/12x2.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/12x1.c", "road");
    setCoordinate(13, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/13x1.c", "road");
    setCoordinate(14, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/14x1.c", "road");
    setCoordinate(15, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/15x1.c", "road");
    setCoordinate(16, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/16x1.c", "road");
    setCoordinate(16, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/16x0.c", "road");
    setCoordinate(15, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/15x0.c", "road");
    setCoordinate(14, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/14x0.c", "road");
    setCoordinate(13, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/13x0.c", "road");
    setExitCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/12x0.c", "north");

    setCoordinate(8, 9,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/upper-lane.c",
        "path");
    setCoordinate(7, 9,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/copse-gate.c",
        "path");
    setCoordinate(6, 9,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/yard.c", "room");
    setCoordinate(6, 8,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/drying-green.c",
        "room");
    setCoordinate(6, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/well-field.c",
        "room");
    setCoordinate(7, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/bean-row.c",
        "room");
    setCoordinate(8, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/ditch-bank.c",
        "path");
    setCoordinate(9, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/low-bridge.c",
        "path");
    setCoordinate(10, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/north-lane.c",
        "path");
    setCoordinate(11, 7,
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/return-post.c",
        "path");

    setCoordinate(18, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/east-bank.c",
        "path");
    setCoordinate(19, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/ford-mouth.c",
        "path");
    setCoordinate(20, 5,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/ford.c",
        "room");
    setCoordinate(20, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/north-shingle.c",
        "room");
    setCoordinate(20, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/reed-pool.c",
        "room");
    setCoordinate(19, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/willow-root.c",
        "room");
    setCoordinate(18, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/old-weir.c",
        "room");
    setCoordinate(18, 4,
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/west-bank.c",
        "path");

    setCoordinate(11, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/stone-turn.c",
        "path");
    setCoordinate(10, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/parcel-stone.c",
        "room");
    setCoordinate(9, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/oak-shelter.c",
        "room");
    setCoordinate(8, 3,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/old-milepost.c",
        "room");
    setCoordinate(8, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/stone-seat.c",
        "room");
    setCoordinate(9, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/survey-line.c",
        "path");
    setCoordinate(10, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/hedge-cut.c",
        "path");
    setCoordinate(11, 2,
        "/areas/northern-road/ethyl-corridor/willowweir/markers/north-return.c",
        "path");

    setCoordinate(17, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/east-track.c",
        "path");
    setCoordinate(18, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/lower-boughs.c",
        "room");
    setCoordinate(19, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/press-yard.c",
        "room");
    setCoordinate(20, 1,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/bee-border.c",
        "room");
    setCoordinate(20, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/high-boughs.c",
        "room");
    setCoordinate(19, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/stone-trough.c",
        "room");
    setCoordinate(18, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/gate-row.c",
        "path");
    setCoordinate(17, 0,
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/north-track.c",
        "path");
}
