const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishVeggieJuice[] =
    "Veggie Juice";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishRelaxTea[] =
    "Relax Tea";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishRaisinBread[] =
    "Raisin Bread";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishChocolateCake[] =
    "Chocolate Cake";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishVeggieLatte[] =
    "Veggie Latte";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_InitialRequestedDishAnnouncement[] =
    "What I want to eat is...\r\n"
    "\"{Var1}\".{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_PraisesPreviouslyDeliveredDish[] =
    "It's delicious.{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishReminderAndAbandonPrompt[] =
    "What I want to eat is...\r\n"
    "\"{Var1}\".\r\n"
    "But, is it too hard?{Press}\p"
    "Can you do it?{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ChoiceContinueCooking[] =
    "I'll try.";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ChoiceAbandonRequest[] =
    "No way.";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_AcceptsRequestedDish[] =
    "Wow, you did it.\r\n"
    "Thank you.{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_TastesRequestedDish[] =
    "Well, let me taste it...{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_FinishesMealAfterAllRequestsCompleted[] =
    "Thank you very much.\r\n"
    "It was delicious!{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ThanksPlayerAfterAllRequestsCompleted[] =
    "Well, thank you again.{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_LeavesAfterCookingRequest[] =
    "Good bye.{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RejectsWrongDishAndOffersAbandonChoice[] =
#ifdef BUGFIX
    "That's not what I asked\r\n"
    "for...{Press}\p"
    "I wanted to eat\r\n"
    "{Var1}.\r\n"
    "Is it too hard to make?{Press}\p"
    "Do you want to keep trying?{Press}";
#else
    "わたしが頼んだのはこれじゃ\r\n"
    "ないよ？{Press}\p"
    "わたしが食べたいのは\r\n"
    "「{Var1}」\r\n"
    "なんだけど…　ムリっぽい？{Press}\p"
    "今回はあきらめる？{Press}";
#endif

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_AcceptsAbandoningRequestAndEndsEvent[] =
    "That's too bad.\r\n"
    "You can try it some other\r\n"
    "time, okay?{Press}";

const char gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_EncouragesPlayerToCompleteRequest[] =
    "I'm looking forward to\r\n"
    "it. Good luck.{Press}";
