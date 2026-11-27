//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Erien brushes straw from her "
        "apron and nods toward the road. @S@'The soil here is thin "
        "but drains well. Oats do best on the upper plot; the garden "
        "beds stay lower where the spring can reach them.'");
    addTopic("the road", "@S@'The watch keeps the grade clear. We "
        "mend the ditch when runoff cuts it, and they bring word "
        "before a repair crew comes through.'");
    addTopic("the stream bridge", "@S@'The stone span is the safest "
        "crossing after rain. Keep to its middle and let a loaded "
        "cart pass before you step onto it.'");
    addTopic("the wildlife", "@D@She points to a line of tracks in "
        "the soft verge. @S@'Deer and foxes come through. They "
        "usually leave when they hear people; give them room.'");
    addTopic("spring bank briefing", "@S@'The spring runlet has "
        "started carrying silt after the animals drink. Check the "
        "stone lip and the lower bank before I move the trough or "
        "change the grazing.'");
    addTopic("spring bank route", "@S@'Follow the narrow path north "
        "from the threshing floor, then turn west at the boundary "
        "stone. Follow the runlet north to the lower trough.'");
    addTopic("spring bank accepted", "@D@Erien marks the spring on "
        "the back of a grain tally. @S@'Find where the water clouds, "
        "then we can keep the bank from washing away.'");
    addTopicEvent("spring bank accepted", "beginSpringBankSurvey");
    addTopic("spring bank findings", "@S@'So the source is clear, "
        "but the herd has worn the lower bank. We can move the trough "
        "onto firmer ground, or rotate grazing until the edge recovers.'");
    addTopic("spring trough moved", "@D@Erien adds a trough move to "
        "the day's work. @S@'We will set it on the gravel and let the "
        "runlet reach it without cutting the bank.'");
    addTopicEvent("spring trough moved", "moveSpringTrough");
    addTopic("spring grazing rotated", "@D@Erien draws a short "
        "rotation beside the field tally. @S@'The upper pasture can "
        "take the herd while this spring edge rests.'");
    addTopicEvent("spring grazing rotated", "rotateSpringGrazing");
    addResponse("first conversation", "How is life here?",
        "@D@Erien smooths the edge of her apron.");
    addResponseTopic("first conversation", "How is life here?",
        "the road");
    addResponse("first conversation", "Is there a bridge nearby?",
        "@D@She nods toward the stream.");
    addResponseTopic("first conversation", "Is there a bridge nearby?",
        "the stream bridge");
    addResponse("first conversation", "Are there dangerous animals?",
        "@D@Erien studies the tracks along the verge.");
    addResponseTopic("first conversation", "Are there dangerous animals?",
        "the wildlife");
    addResponse("first conversation", "Why is the spring water cloudy?",
        "@D@You ask Erien about the spring runlet.");
    addResponseTopic("first conversation",
        "Why is the spring water cloudy?", "spring bank briefing");
    addResponse("spring bank briefing", "Where should I look?",
        "@D@You ask where the water first turns cloudy.");
    addResponseTopic("spring bank briefing", "Where should I look?",
        "spring bank route");
    addResponse("spring bank route", "I will inspect the spring and bank.",
        "@D@You agree to trace the water before the animals are moved.");
    addResponseTopic("spring bank route",
        "I will inspect the spring and bank.", "spring bank accepted");
    addResponse("first conversation", "I traced the spring bank.",
        "@D@You report the clear source and the muddy lower watering place.");
    addResponsePrerequisite("first conversation",
        "I traced the spring bank.", ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/"
                    "ethyl-tirath-open-meadows/quests/spring-bank.c",
                "value":"ready"
            ])
        ]));
    addResponseTopic("first conversation", "I traced the spring bank.",
        "spring bank findings");
    addResponse("spring bank findings", "Move the trough to firm ground.",
        "@D@You suggest moving the shared trough away from the soft bank.");
    addResponseTopic("spring bank findings",
        "Move the trough to firm ground.", "spring trough moved");
    addResponse("spring bank findings",
        "Rotate grazing until the bank recovers.",
        "@D@You suggest resting the spring edge for a time.");
    addResponseTopic("spring bank findings",
        "Rotate grazing until the bank recovers.",
        "spring grazing rotated");
}
