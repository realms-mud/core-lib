//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

protected mapping Locations = ([
    "argalach castle":([
        "name": "Argalach Castle",
        "entry point":
            "/lib/modules/domains/trading/ports/argalach-castle.c",
        "entry coordinate": "0x2",
        "authored region": "/areas/argalach-castle/grounds/region.c",
        "fixed emplacement segment anchors": ([
            "northwest castle tower": "0x2"
        ]),
        "unit station segment anchors": ([
            "northwest castle tower": ({ "0x2" }),
            "keep": ({ "2x0" })
        ]),
        "structural component segment anchors": ([
            "northwest castle tower": ({ "0x2" }),
            "wall": ({ "1x2" }),
            "keep": ({ "2x0" }),
            "storage northwest castle building": ({ "1x0" })
        ]),
        "title": "##Count## of Argalach",
        "type": "castle"
    ]),
    "durthan castle":([
        "name": "Durthan Castle",
        "entry point": "/lib/areas/eledhel/durthan/entry.c",
        "entry coordinate": "17x1",
        "title": "##Count## of Durthan",
        "type": "castle"
    ]),
    "argalen keep":([
        "name": "Argalen Keep",
        "entry point": "/areas/argalen-keep/surrounding/12x8.c",
        "entry coordinate": "5x0",
        "authored region": "/areas/argalen-keep/keep-interior/region.c",
        "title": "Lord Argalen",
        "type": "castle"
    ]),
    "eledhel trading post":([
        "name": "Eledhel Trading Post",
        "entry point": "/lib/modules/domains/trading/ports/eledhel.c",
        "type": "trading post"
    ]),
    "hillgarath trading post":([
        "name": "Hillgarath Trading Post",
        "entry point": "/lib/modules/domains/trading/ports/hillgarath.c",
        "type": "trading post"
    ]),
    "minlach trading post":([
        "name": "Minlach Trading Post",
        "entry point": "/lib/modules/domains/trading/ports/minlach.c",
        "type": "trading post"
    ]),
    "adurin trading post":([
        "name": "Adurin Trading Post",
        "entry point": "/lib/modules/domains/trading/ports/adurin.c",
        "type": "trading post"
    ]),
    "linwaeth trading post":([
        "name": "Linwaeth Trading Post",
        "entry point": "/lib/modules/domains/trading/ports/linwaeth.c",
        "type": "trading post"
    ]),
    "ethyl-tirath trading post":([
        "name": "Ethyl-Tirath Trading Post",
        "entry point": "/lib/modules/domains/trading/ports/ethyl-tirath.c",
        "type": "trading post"
    ]),
]);

protected mapping AuthoredHoldings = ([
    "house aladain":([
        "id": "house-aladain",
        "name": "House Aladain",
        "owner": "Lord and Lady Aladain",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/aladain/grounds/3x4.c",
        "type": "keep"
    ]),
    "house anduradan":([
        "id": "house-anduradan",
        "name": "House Anduradan",
        "owner": "Lord Aerandir Anduradan",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/anduradan/grounds/0x2.c",
        "type": "keep"
    ]),
    "house belectar":([
        "id": "house-belectar",
        "name": "House Belectar",
        "owner": "Lord Arawn Belectar",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/belectar/grounds/0x0.c",
        "type": "keep"
    ]),
    "house belathon":([
        "id": "house-belathon",
        "name": "House Belathon",
        "owner": "Brena Belathon",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/belathon/grounds/0x2.c",
        "type": "keep"
    ]),
    "house dalthren":([
        "id": "house-dalthren",
        "name": "House Dalthren",
        "owner": "Aelinwen Dalthren",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/dalthren/grounds/0x2.c",
        "type": "keep"
    ]),
    "house erator":([
        "id": "house-erator",
        "name": "House Erator",
        "owner": "House Erator",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/erator/grounds/0x0.c",
        "type": "keep"
    ]),
    "house eolach":([
        "id": "house-eolach",
        "name": "House Eolach",
        "owner": "Lord Balechor",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/eolach/grounds/0x2.c",
        "type": "keep"
    ]),
    "house hrondil":([
        "id": "house-hrondil",
        "name": "House Hrondil",
        "owner": "Lord Gunther Hrondil",
        "allegiance": "Eledhel",
        "entry point": "/areas/hrondil/grounds/0x0.c",
        "type": "keep"
    ]),
    "house gundil":([
        "id": "house-gundil",
        "name": "House Gundil",
        "owner": "Lord Gruffyd and Lady Alyssa",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/gundil/grounds/0x0.c",
        "type": "keep"
    ]),
    "house kirin":([
        "id": "house-kirin",
        "name": "House Kirin",
        "owner": "General Kirin and Lady Riana",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/kirin/grounds/0x2.c",
        "type": "keep"
    ]),
    "house oeldhen":([
        "id": "house-oeldhen",
        "name": "House Oeldhen",
        "owner": "House Oeldhen",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/oeldhen/grounds/0x2.c",
        "type": "keep"
    ]),
    "house llenwych":([
        "id": "house-llenwych",
        "name": "House Llenwych",
        "owner": "House Llenwych",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/llenwych/grounds/0x2.c",
        "type": "keep"
    ]),
    "house urdhan":([
        "id": "house-urdhan",
        "name": "House Urdhan",
        "owner": "House Urdhan",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/urdhan/grounds/0x2.c",
        "type": "keep"
    ]),
    "house hador":([
        "id": "house-hador",
        "name": "House Hador",
        "owner": "House Hador",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/hador/grounds/0x2.c",
        "type": "keep"
    ]),
    "house hadrath":([
        "id": "house-hadrath",
        "name": "House Hadrath",
        "owner": "House Hadrath",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/hadrath/grounds/0x2.c",
        "type": "keep"
    ]),
    "house endur":([
        "id": "house-endur",
        "name": "House Endur",
        "owner": "House Endur",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/endur/grounds/0x2.c",
        "type": "keep"
    ]),
    "house celedrath":([
        "id": "house-celedrath",
        "name": "House Celedrath",
        "owner": "Celedrath household",
        "allegiance": "Eledhel",
        "entry point":
            "/areas/eledhel/estates/celedrath/grounds/0x2.c",
        "type": "keep"
    ]),
    "house arthellyn":([
        "id": "house-arthellyn",
        "name": "House Arthellyn",
        "owner": "Lord Tirian Arthellyn",
        "allegiance": "Eledhel",
        "entry point": "/areas/arthellyn/grounds/12x1.c",
        "type": "keep"
    ])
]);
