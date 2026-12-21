#include "horse_race.hh"

char const gText_HorseRace_BuyTicketDeclined[] =
    "買わないのかい？";

char const gText_HorseRace_Yes[] =
    "はい";

char const gText_HorseRace_No[] =
    "いいえ";

char const gText_HorseRace_ComeAgain[] =
    "\p"
    "またおいで。{Press}";

char const gText_HorseRace_TakeYourTime[] =
    "\p"
    "ゆっくり選ぶといいよ。{Press}";

char const gText_HorseRace_TicketPurchaseConfirmation[] =
    "これでいいかい？";

char const gText_HorseRace_TicketPurchaseApproval[] =
    "\p"
    "はい、どうぞ。\r\n"
    "幸運を祈っているよ。{Press}";

char const gText_HorseRace_TicketPurchaseApproval_2[] =
    "\p"
    "はい、どうぞ。\r\n"
    "頑張るんだよ。{Press}";

char const gText_HorseRace_ChangeMind[] =
    "\p"
    "やめるのかい？{Press}";

char const gText_HorseRace_ExplanationQuestion[] =
    "草競馬の説明を聞くかい？";

char const gText_HorseRace_ExplanationBasics[] =
    "\p"
    "それじゃあ、今からレースの\r\n"
    "説明を始めるよ。{Press}\r\n"
    "馬の走るスピードを上げたい\r\n"
    "時は、Ａボタンをおしてね。{Press}\r\n"
    "ただし、馬のスピードが上がる\r\n"
    "と、その分馬のスタミナも\r\n"
    "なくなってしまうよ。{Press}";

char const gText_HorseRace_ExplanationGreenStamina[] =
    "\p"
    "馬のふきだしが緑のときは\r\n"
    "スタミナが十分ある状態だよ。{Press}";

char const gText_HorseRace_ExplanationYellowStamina[] =
    "\p"
    "加速してスタミナがなくなると\r\n"
    "ふきだしが黄色に変わるよ。{Press}";

char const gText_HorseRace_ExplanationRedStamina[] =
    "\p"
    "さらに加速していくと\r\n"
    "ふきだしが赤になるよ。{Press}\r\n"
    "赤のときはＡボタンを押しても\r\n"
    "加速しないから気をつけてね。{Press}";

char const gText_HorseRace_ExplanationStaminaRecovery[] =
    "\p"
    "Ａボタンをおしていない間は、\r\n"
    "馬のスタミナが戻っていくよ。{Press}\r\n"
    "自分の馬のふきだしを見ながら\r\n"
    "上手にボタンを押しましょう。{Press}";

char const gText_HorseRace_ExplanationUnderstoodQuestion[] =
    "分かったかい？";

char const gText_HorseRace_ExplanationUnderstood[] =
    "分かった";

char const gText_HorseRace_ExplanationRepeat[] =
    "もう１度説明を聞く";

char const gText_HorseRace_StartRace[] =
    "\p"
    "じゃあ、始めよう。{Press}";

char const gText_HorseRace_RaceStartAnnouncement[] =
    "\p"
    "１番\xFC\r\n"
    "２番\xFD{Press}\r\n"
    "３番\xFE\r\n"
    "４番\xFF{Press}\r\n"
    "まもなく出走いたします。{Press}\p"
    "よーい………{Press}";

char const gText_HorseRace_RaceResults[] =
    "\p"
    "ただいまのレース\r\n"
    "１着\xFC\r\n"
    "２着\xFD{Press}\r\n"
    "３着\xFE\r\n"
    "４着\xFF{Press}\r\n"
    "以上のように確定しました。{Press}";

char const gText_HorseRace_RacePayouts[] =
    "\p"
    "第\xFAレースの配当は\r\n"
    "このようになっております。{Press}";

char const gText_HorseRace_MedalExchangeExplanation[] =
    "\p"
    "メダルを景品に替えたい時は、\r\n"
    "受付にいる私に言って下さい。{Press}\r\n"
    "メダルは草競馬でしか景品に\r\n"
    "替えることが出来ないから、\r\n"
    "忘れないようにね。{Press}";

typedef unsigned short u16;

extern u16 const gHorseRaceTicketCharacterCodes[20] = {
    "０１２３４５６７８９枚倍Ｇ現在のメダル数"
};

extern char const gText_HorseRace_TicketTitle[] =
    "第　レース　勝ち馬投票券";

extern char const gText_HorseRace_TicketConfirm[] =
    "　　決定";

extern char const gText_HorseRace_TicketMedalsToWin[] =
    "　もらえるメダル数　";

extern char const gText_HorseRace_TicketDPadUpDown[] =
    " 十字ボタン上下";

extern char const gText_HorseRace_TicketSelectHorse[] =
    " 　…チケットを買う馬を選ぶ";

extern char const gText_HorseRace_TicketDPadLeftRight[] =
    " 十字ボタン左右";

extern char const gText_HorseRace_TicketChangeQuantity[] =
    " 　…チケットの数を変える";

extern char const gText_HorseRace_TicketLRButtons[] =
    " Ｌボタン·Ｒボタン";

extern char const gText_HorseRace_TicketChangeQuantityByTen[] =
    " 　…チケット１０枚ずつ変える";

extern char const gText_HorseRace_TicketChangeQuantityByTen_2[] =
    " ";

extern char const gText_HorseRace_TicketMoveCursorToConfirm[] =
    " カーソルを決定にあわせて";

extern char const gText_HorseRace_TicketBuy[] =
    " Ａボタンで購入。買わない時は";

extern char const gText_HorseRace_TicketCancel[] =
    " Ｂボタンでキャンセル。";
